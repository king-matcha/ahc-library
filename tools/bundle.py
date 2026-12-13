"""Inline unconditional quoted includes from include/ahc in a C++ solution."""
import argparse
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
HEADERS = ROOT / "include" / "ahc"
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"\s*(?://.*)?$')
MARKER = "// AHC_LIB generated file."


def git(*args):
    return subprocess.check_output(["git", "-C", str(ROOT), *args]).decode("utf-8-sig").replace("\r\n", "\n")


def bundle(source, repo):
    seen = set()
    if repo:
        if not re.fullmatch(r"[A-Za-z0-9-]+/[A-Za-z0-9_.-]+", repo):
            raise ValueError("Use --repo OWNER/REPOSITORY")
        if Path(git("rev-parse", "--show-toplevel").strip()).resolve() != ROOT:
            raise ValueError("Initialize Git at the library root first")
        sha = git("rev-parse", "--verify", "HEAD").strip()

    def expand(path, is_header=False):
        if path in seen:
            return []
        seen.add(path)
        text = path.read_text(encoding="utf-8-sig")
        lines = []
        if is_header:
            name = path.relative_to(ROOT).as_posix()
            if repo:
                if git("show", f"{sha}:{name}") != text:
                    raise ValueError(f"Header differs from HEAD: {name}")
                lines.append(f"// Source: https://github.com/{repo}/blob/{sha}/{name}")
            else:
                lines.append(f"// Practice only: {name}")
        for line in text.splitlines():
            if is_header and line.strip() == "#pragma once":
                continue
            match = INCLUDE.fullmatch(line)
            if match:
                header = (path.parent / match[1]).resolve(strict=True)
                if not header.is_relative_to(HEADERS) or header.suffix != ".hpp":
                    raise ValueError(f"Only AHC_LIB headers can be bundled: {match[1]}")
                lines.extend(expand(header, True))
            elif re.match(r'^\s*#\s*include\s*["<]', line) and (
                    '"' in line.split("//")[0] or "<ahc/" in line):
                raise ValueError(f"Unsupported include: {line}")
            else:
                lines.append(line)
        return lines

    return "\n".join([MARKER, *expand(source), ""])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("-o", "--output", type=Path, required=True)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--practice", action="store_true", help="Skip GitHub links for local practice")
    group.add_argument("--repo", help="Published GitHub repository, e.g. owner/ahc-library")
    args = parser.parse_args()
    try:
        src = args.source.resolve(strict=True)
        dst = args.output.resolve()
        if dst == src or dst.suffix != ".cpp":
            raise ValueError("Choose a separate .cpp output file")
        if dst.exists() and not dst.read_text(encoding="utf-8").startswith(MARKER + "\n"):
            raise ValueError("Refusing to overwrite an existing source file")
        result = bundle(src, args.repo)
        dst.write_text(result, encoding="utf-8", newline="\n")
        print(dst)
    except (ValueError, OSError, subprocess.CalledProcessError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()

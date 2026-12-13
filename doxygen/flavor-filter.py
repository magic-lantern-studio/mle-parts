#!/usr/bin/env python3
"""Doxygen input filter: mark what only the rehearsal flavor declares.

Each declaration inside an MLE_REHEARSAL block gets \\rehearsalonly in its
comment. No lines are added, so that line numbers still match the sources.
"""
import re
import sys

CONDITIONAL = re.compile(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)')
# A member function or data member, and the name it declares.
DECLARATION = re.compile(r'\s*(?:(?:virtual|static|typedef|unsigned|const)\s+)*'
                         r'[A-Za-z_][\w:]*[\w:<>\s,\*&]*?[\s\*&]'
                         r'([A-Za-z_]\w*)\s*(?:\(|\[|;|,)')
SKIP = re.compile(r'\s*(?:public|protected|private|class\s+\w+\s*;|return\b|delete\b|\{|\})')


def rehearsal_lines(lines):
    """The numbers of the lines that only a rehearsal build compiles, and the
    names that the other builds declare instead."""
    inside, others, stack = set(), set(), []   # stack: True, False or None
    for n, line in enumerate(lines):
        m = CONDITIONAL.match(line)
        if m:
            directive, rest = m.groups()
            if directive in ('if', 'ifdef', 'ifndef'):
                named = re.search(r'\bMLE_REHEARSAL\b', rest)
                stack.append(None if not named else
                             not (directive == 'ifndef' or '!' in rest))
            elif directive in ('else', 'elif') and stack and stack[-1] is not None:
                stack[-1] = not stack[-1]
            elif directive == 'endif' and stack:
                stack.pop()
        elif True in stack:
            inside.add(n)
        elif False in stack:
            d = DECLARATION.match(line)
            if d and not SKIP.match(line):
                others.add(d.group(1))
    return inside, others


def mark(lines):
    inside, others = rehearsal_lines(lines)
    comment_end = None      # the line that closes the doc comment just seen
    in_comment = is_doc = False
    open_declaration = False
    depth = 0               # braces of a body or a nested type
    for n, line in enumerate(lines):
        text = line.strip()
        if in_comment:
            if '*/' in text:
                in_comment = False
                comment_end = n if is_doc else None
            continue
        if text.startswith('/*'):
            is_doc = text.startswith(('/**', '/*!'))
            if '*/' in text:
                comment_end = n if is_doc else None
            else:
                in_comment = True
            continue
        if not text or text.startswith(('//', '#')):
            continue
        code = re.sub(r'//.*|/\*.*?\*/', '', text).strip()
        if open_declaration or depth:
            depth += code.count('{') - code.count('}')
            open_declaration = not depth and not code.endswith((';', '}'))
            continue
        d = DECLARATION.match(line)
        if n in inside and d and not SKIP.match(line) and d.group(1) not in others:
            if comment_end is not None and comment_end in inside:
                lines[comment_end] = re.sub(r'\*+/(?!.*\*/)', r'\\rehearsalonly */',
                                            lines[comment_end])
            else:
                indent = line[:len(line) - len(line.lstrip())]
                lines[n] = indent + '/** \\rehearsalonly */ ' + line.lstrip()
            depth += code.count('{') - code.count('}')
            open_declaration = not depth and not code.endswith((';', '}'))
        comment_end = None
    return lines


if __name__ == '__main__':
    with open(sys.argv[1], encoding='latin-1', newline='') as source:
        content = source.read()
    sys.stdout.buffer.write('\n'.join(mark(content.split('\n'))).encode('latin-1'))

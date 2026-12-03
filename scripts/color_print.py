"""Build both color editions and check the rendered PDFs before publishing."""
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys

import pymupdf

import build as notebook
from metadata import load_chapters
from typeset import COLORS
from verification import publication_coverage

ROOT = Path(__file__).resolve().parents[1]
DICTIONARY = ROOT / 'pattern-dictionary'
PROOF = ROOT / 'build/color-print'


def inspect_pdf(path, expected_pages, required_roles):
    rgb = {role: tuple(bytes.fromhex(COLORS[role])) for role in required_roles}
    counts = Counter()
    links = 0
    with pymupdf.open(path) as doc:
        outline = doc.get_toc()
        pages = [page for level, _, page in outline if level == 2]
        if pages != expected_pages or any(not 1 <= p <= len(doc) for _, _, p in outline):
            raise ValueError(f'{path.name}: bookmark and TeX page targets differ')
        for page in doc:
            blocks = page.get_text('dict', flags=pymupdf.TEXTFLAGS_TEXT)['blocks']
            spans = [span for block in blocks for line in block.get('lines', [])
                     for span in line['spans'] if span['text'].strip()]
            if not spans:
                raise ValueError(f'{path.name}: empty page {page.number + 1}')
            for link in page.get_links():
                if link['kind'] == pymupdf.LINK_URI:
                    continue
                if not 0 <= link.get('page', -1) < len(doc):
                    raise ValueError(f'{path.name}: broken link on page {page.number + 1}')
                links += 1
            # The LaTeX syntax formatter rounds RGB components to two decimals.
            for color, freq in Counter(s['color'] for s in spans).items():
                channels = color.to_bytes(3, 'big')
                for role, target in rgb.items():
                    if max(abs(a-b) for a, b in zip(channels, target)) <= 3:
                        counts[role] += freq
        if missing := set(required_roles) - counts.keys():
            raise ValueError(f'{path.name}: missing printed roles {sorted(missing)}')
        if not links:
            raise ValueError(f'{path.name}: PDF has no internal links')
        return dict(pages=len(doc), entries=len(pages), links=links,
                    colored_spans=dict(counts), sha256=hashlib.sha256(path.read_bytes()).hexdigest())


def check_log(path):
    log = path.read_text(encoding='utf-8', errors='replace')
    if re.search(r'Missing character:|There were undefined references|Overfull \\hbox', log):
        raise ValueError(f'Check glyphs, references and line overflow in {path}')


def main():
    PROOF.mkdir(parents=True, exist_ok=True)
    try:
        publication_coverage()
    except ValueError:
        subprocess.run([sys.executable, 'scripts/verify.py', '--pch'], cwd=ROOT, check=True)

    notebook.prepare()
    main_pdf = notebook.compile_pdf()
    check_log(ROOT / 'build/BlueLagoon.log')
    chapters = load_chapters()
    labels = dict(re.findall(r'\\newlabel\{(code:[^}]+)\}\{\{[^}]*\}\{(\d+)\}',
                             (ROOT / 'build/BlueLagoon.aux').read_text(encoding='utf-8')))
    main_pages = [int(labels['code:' + re.sub(r'[^a-zA-Z0-9]', '-', entry['path'])])
                  for chapter in chapters for entry in chapter['entries']]
    main_check = inspect_pdf(main_pdf, main_pages, ['Heading', 'Accent', 'Condition', 'Complexity',
                                                     'CodeControl', 'CodeLiteral', 'CodeFunction'])

    tex = PROOF / 'dictionary.tex'
    subprocess.run([sys.executable, '-X', 'utf8', str(DICTIONARY / 'scripts/build.py'),
                    '--pdf', '--tex-path', str(tex)], cwd=ROOT, check=True)
    check_log(tex.with_suffix('.log'))
    aux = tex.with_suffix('.aux').read_text(encoding='utf-8')
    pages = {key: int(page) for key, page in
             re.findall(r'\\newlabel\{([MDNCQI]\d+)\}\{\{\}\{(\d+)\}', aux)}
    data = json.loads((DICTIONARY / 'source/entries.json').read_text(encoding='utf-8'))
    if set(pages) != {card['id'] for card in data['cards']}:
        raise ValueError('Dictionary labels differ from the maintained card IDs')
    dictionary_pdf = tex.with_suffix('.pdf')
    dictionary_check = inspect_pdf(dictionary_pdf, list(pages.values()), ['Heading', 'Accent', 'Condition'])
    with pymupdf.open(dictionary_pdf) as doc:
        bookmarks = {title.split()[0]: page for level, title, page in doc.get_toc() if level == 2}
        if bookmarks != pages:
            raise ValueError('Dictionary bookmark IDs do not match their target pages')

    notebook.publish_pdf(main_pdf)
    shutil.copyfile(tex, DICTIONARY / tex.name)
    shutil.copyfile(dictionary_pdf, DICTIONARY / dictionary_pdf.name)
    (DICTIONARY / 'source/page-map.json').write_text(
        json.dumps(pages, sort_keys=True, indent=2) + '\n', encoding='utf-8', newline='\n')
    notebook.write_json(PROOF / 'checks.json', {'notebook': main_check, 'dictionary': dictionary_check})
    for name, result in [('Notebook', main_check), ('Dictionary', dictionary_check)]:
        print(f"{name}: {result['pages']} pages, {result['entries']} entries, {result['links']} internal links")


if __name__ == '__main__':
    main()

"""Shared color roles for the standalone dictionary and the main notebook."""
import json
import re
from pathlib import Path

THEME = Path(__file__).resolve().parents[1] / 'print-theme.json'


def luminance(color):
    channels = [int(color[i:i + 2], 16) / 255 for i in (0, 2, 4)]
    linear = [x / 12.92 if x <= 0.04045 else ((x + 0.055) / 1.055) ** 2.4
              for x in channels]
    return sum(x * w for x, w in zip(linear, (0.2126, 0.7152, 0.0722)))


def load_palette():
    colors = json.loads(THEME.read_text(encoding='utf-8'))
    roles = {'Heading', 'Accent', 'Condition', 'Complexity', 'Comment', 'Ink', 'Tint',
             'CodeControl', 'CodeLiteral', 'CodeFunction', 'CodeType'}
    if set(colors) != roles or not all(re.fullmatch(r'[A-Fa-f0-9]{6}', x) for x in colors.values()):
        raise ValueError(f'{THEME.name}: expected {sorted(roles)}, each with six hex digits')
    for role in sorted(roles - {'Tint'}):
        light = luminance(colors[role])
        background = luminance(colors['Tint']) if role == 'Condition' else 1
        if (background + 0.05) / (light + 0.05) < 4.5:
            raise ValueError(f'{THEME.name}: {role} has insufficient text contrast')
    return colors


def tex_palette(colors):
    return '\n'.join(r'\definecolor{BL' + role + '}{HTML}{' + rgb + '}'
                     for role, rgb in colors.items())

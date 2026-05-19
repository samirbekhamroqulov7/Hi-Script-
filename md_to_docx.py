#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Convert DOKLAD markdown to .docx"""
import re
from docx import Document
from docx.shared import Pt, Cm, Inches, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT

doc = Document()

# Page margins
for section in doc.sections:
    section.top_margin = Cm(2)
    section.bottom_margin = Cm(2)
    section.left_margin = Cm(3)
    section.right_margin = Cm(1.5)

style = doc.styles['Normal']
style.font.name = 'Times New Roman'
style.font.size = Pt(14)
style.paragraph_format.line_spacing = 1.5

# Read markdown
with open(r"C:\Projects\Hi Script!\DOKLAD_Yakuniy_Loyiha.md", "r", encoding="utf-8") as f:
    lines = f.readlines()

def add_heading(text, level):
    h = doc.add_heading(text, level=level)
    for run in h.runs:
        run.font.name = 'Times New Roman'
        run.font.color.rgb = RGBColor(0, 0, 0)
    return h

def add_para(text, bold=False, align=None, size=None):
    p = doc.add_paragraph()
    if align == 'center':
        p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    run.font.name = 'Times New Roman'
    run.font.size = Pt(size or 14)
    run.bold = bold
    return p

in_code = False
code_lines = []
in_table = False
table_rows = []
i = 0

while i < len(lines):
    line = lines[i].rstrip('\n')
    
    # Code blocks
    if line.startswith('```'):
        if in_code:
            # End code block
            code_text = '\n'.join(code_lines)
            p = doc.add_paragraph()
            p.paragraph_format.left_indent = Cm(1)
            run = p.add_run(code_text)
            run.font.name = 'Consolas'
            run.font.size = Pt(10)
            code_lines = []
            in_code = False
        else:
            in_code = True
            code_lines = []
        i += 1
        continue
    
    if in_code:
        code_lines.append(line)
        i += 1
        continue
    
    # Tables
    if '|' in line and line.strip().startswith('|'):
        cells = [c.strip() for c in line.split('|')[1:-1]]
        if cells and all(set(c) <= set('-: ') for c in cells):
            # separator row, skip
            i += 1
            continue
        table_rows.append(cells)
        # Check if next line is also table
        if i + 1 < len(lines) and '|' in lines[i+1] and lines[i+1].strip().startswith('|'):
            i += 1
            continue
        else:
            # Flush table
            if table_rows:
                cols = max(len(r) for r in table_rows)
                tbl = doc.add_table(rows=len(table_rows), cols=cols)
                tbl.style = 'Table Grid'
                for ri, row in enumerate(table_rows):
                    for ci, cell in enumerate(row):
                        if ci < cols:
                            tbl.rows[ri].cells[ci].text = cell
                            for p in tbl.rows[ri].cells[ci].paragraphs:
                                for run in p.runs:
                                    run.font.name = 'Times New Roman'
                                    run.font.size = Pt(11)
                table_rows = []
            i += 1
            continue
    
    # Headings
    if line.startswith('# ') and not line.startswith('# #'):
        add_heading(line[2:].strip(), 1)
        i += 1
        continue
    if line.startswith('## '):
        add_heading(line[3:].strip(), 2)
        i += 1
        continue
    if line.startswith('### '):
        add_heading(line[4:].strip(), 3)
        i += 1
        continue
    
    # Horizontal rule
    if line.strip() == '---':
        i += 1
        continue
    
    # Bullet points
    if line.startswith('- ') or line.startswith('* '):
        p = doc.add_paragraph(line[2:], style='List Bullet')
        for run in p.runs:
            run.font.name = 'Times New Roman'
            run.font.size = Pt(14)
        i += 1
        continue
    
    # Numbered list
    m = re.match(r'^(\d+)\.\s+(.+)', line)
    if m:
        p = doc.add_paragraph(m.group(2), style='List Number')
        for run in p.runs:
            run.font.name = 'Times New Roman'
            run.font.size = Pt(14)
        i += 1
        continue
    
    # Bold text lines
    if line.startswith('**') and line.endswith('**'):
        add_para(line.strip('*').strip(), bold=True)
        i += 1
        continue
    
    # Empty lines
    if not line.strip():
        i += 1
        continue
    
    # Regular paragraph
    # Clean markdown formatting
    clean = line.replace('**', '').replace('`', '').strip()
    if clean:
        add_para(clean)
    
    i += 1

# Save
output = r"C:\Projects\Hi Script!\DOKLAD_Yakuniy_Loyiha.docx"
doc.save(output)
print(f"Saved: {output}")

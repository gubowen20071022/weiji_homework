---
name: latex-homework
description: 'Generate Chinese university homework/coursework reports in LaTeX. Use for producing formatted PDF reports from Chinese academic content, writing course assignments, or creating structured LaTeX documents with code listings (asm/C/bash), tables, figures, fancyhdr headers, and enumerate with circled numbers. Triggers: 大作业报告, LaTeX 报告, 课程报告, homework template, ctexart.'
argument-hint: '[topic or markdown file to convert]'
---

# LaTeX Homework Report Generator

Generate beautifully formatted Chinese homework/coursework reports as PDF using XeLaTeX.

## When to Use
- Writing Chinese-language university assignment reports
- Converting Markdown reports into typeset PDF
- Creating structured documents with code listings, tables, and figures
- Reports requiring student info (name, student ID, class) in the header of the first page only

## File Structure

```
<project>/
├── main.tex              # Main document (use template below)
├── picture/              # Images and screenshots
│   └── result.png
└── .latexmkrc            # Force xelatex (required)
```

## `.latexmkrc` (REQUIRED — save at project root)

```perl
$pdf_mode = 5;        # use xelatex
$pdflatex = 'xelatex %O %S';
```

Without this file, LaTeX Workshop in VS Code will try `pdflatex` which cannot handle UTF-8 Chinese.

## LaTeX Template

The full template is in [assets/template.tex](./assets/template.tex). Key settings:

| Feature | Setting |
|---------|---------|
| Engine | XeLaTeX |
| Document class | `ctexart` (UTF-8 Chinese) |
| Font size | `\zihao{-4}` (12bp) |
| Margins | 2.5 cm all sides |
| Line spacing | 1.5× |
| Code listings | `listings` + `xcolor`, gray background, no syntax parsing for asm |

## Procedure

1. Copy [assets/template.tex](./assets/template.tex) to the project as `main.tex`
2. Copy the `.latexmkrc` content above to the project root
3. Fill in `\title{}`, `\author{}`, `\date{}`
4. Edit `\fancypagestyle{firstpage}` to set 姓名/学号/班级
5. Replace body content with the actual report
6. Put images in `picture/` folder
7. Compile: `latexmk main.tex` or save in VS Code

## Key Styling Rules

- **Enumerate with circled numbers**: `\begin{enumerate}[nosep,label=\textcircled{\arabic*}]`
- **No itemize bullets**: Always use enumerate with `label=---` or circled numbers, never `\item` with `•`
- **asm listings**: No syntax parsing — `label={}` in `\lstdefinestyle{asm}` stays empty
- **First-page header only**: `\fancypagestyle{firstpage}` + `\thispagestyle{firstpage}` after `\maketitle`
- **`\author{}`**: Set to student name, shows below title

## Required Packages

```latex
\usepackage{ctexart}     % via \documentclass
\usepackage{geometry}    % margins
\usepackage{booktabs}    % professional tables
\usepackage{enumitem}    % custom list labels
\usepackage{setspace}    % line spacing
\usepackage{listings}    % code blocks
\usepackage{xcolor}      % code block colors
\usepackage{graphicx}    % images
\usepackage{fancyhdr}    % first-page header
\usepackage{hyperref}    % clickable links
```

## Common Pitfalls

1. **`$` in asm code causes crash**: `listings` tries to parse `$` as math mode. Set `mathescape=false` in `\lstset{}`.
2. **`pdflatex` fails on Chinese**: Always use `xelatex` via `.latexmkrc`.
3. **First-page header repeats**: `\maketitle` internally sets `\thispagestyle{plain}`. Override with `\thispagestyle{firstpage}` AFTER `\maketitle`.

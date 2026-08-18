# Source2HTML - C Source Code to HTML Converter

## Overview
Source2HTML is a command-line C application that reads a C source file and generates an HTML file with preserved formatting and color-coded source constructs. The approach follows the supplied project explanation: read the source character by character, maintain parser state, generate parser events, and convert events to HTML/CSS.

## Objectives
- Read a C source file.
- Generate `<source>.html`.
- Preserve spaces, tabs and line breaks.
- Highlight single-line and multi-line comments, preprocessor directives, keywords, identifiers, numbers, strings, characters and operators.
- Use an external CSS file for colors.
- Demonstrate a state/event based parser.

## Structure
```text
source2html/
├── main.c          -> command-line handling and program flow
├── parser.c        -> character scanning and parser events
├── source2html.c   -> event-to-HTML conversion
├── utils.c         -> HTML escaping
├── source2html.h   -> states, events, structures and declarations
├── styles.css      -> color/style definitions
├── sample.c        -> test C source
├── Makefile        -> build automation
└── README.md
```

## Build
```bash
gcc main.c parser.c source2html.c utils.c -o source2html
```
Or:
```bash
make
```
On Windows, you can also run:
```bat
build.bat
```

## Run
```bash
./source2html sample.c
```
On Windows:
```bat
source2html.exe sample.c
```
Output:
```text
sample.c.html
```
Open the generated HTML file in a browser.

## Parser states
`STATE_IDLE`, `STATE_SINGLE_LINE_COMMENT`, `STATE_MULTI_LINE_COMMENT`, `STATE_PREPROCESSOR`, `STATE_STRING`, `STATE_CHARACTER`.

## Event types
`EVENT_EOF`, `EVENT_TEXT`, `EVENT_SINGLE_LINE_COMMENT`, `EVENT_MULTI_LINE_COMMENT`, `EVENT_PREPROCESSOR`, `EVENT_KEYWORD`, `EVENT_IDENTIFIER`, `EVENT_NUMBER`, `EVENT_STRING`, `EVENT_CHARACTER`, `EVENT_OPERATOR`.

## Color mapping
- Comments -> blue
- Preprocessor -> purple
- Keywords -> green
- Numbers -> teal
- Strings/characters -> brown
- Operators -> red

## Limitations
This project is a source-code highlighter/converter, not a complete C compiler. It does not perform semantic analysis or full C grammar validation. The supplied explanation indicates that the remaining token/event types can be extended using the same state and event approach.

## Viva
**What is Source2HTML?** It converts C source code into HTML while preserving formatting and applying colors.

**Why use `<pre>`?** It preserves source-code whitespace and line breaks.

**Why use CSS?** CSS separates presentation/color definitions from the generated HTML.

**Why use parser states?** Different constructs have different start/end conditions, so the parser needs to remember the current construct.

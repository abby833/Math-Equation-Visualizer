# Math Equation Visualizer

A desktop application written in C++ using **WinBGIm** that parses raw mathematical expressions, builds an **Expression Tree**, and recursively renders them in standard mathematical notation.

## Tech Stack & Core Concepts
- **Language:** C++
- **Graphics Library:** WinBGIm (`winbgim.h`)
- **Algorithms & Data Structures:** Custom Tokenizer & Syntax Validator, Shunting-Yard Algorithm (Infix to Postfix), Binary Expression Trees, Recursive Layout & Rendering

## Features
- **Syntax Validation:** Checks balanced parentheses, valid number formats, and operator/function placement with on-screen error feedback.
- **Expression Tree Rendering:** Recursively measures bounding boxes and baseline axes to properly align nested fractions, exponents, radicals, and parentheses.
- **Interactive Notation Prompts:** Pop-up dialogs let you specify bounds for integrals (`integr`), variables and targets for limits (`lim`), indices for summations (`sum`) and products (`prod`), and root degrees for radicals (`rad`).
- **UI & Navigation:**
  - Light / Dark mode toggle
  - Formula History window (`H`) to reload previously rendered equations
  - Built-in Help reference (`?`)
  - Canvas navigation for large formulas using keyboard controls

## Supported Syntax

| Category | Supported Elements |
| :--- | :--- |
| **Operators** | `+`, `-`, `*`, `/`, `^`, unary `-` |
| **Trigonometric** | `sin()`, `cos()`, `tg()`, `ctg()`, `arcsin()`, `arccos()`, `arctg()`, `arcctg()` |
| **Logarithms** | `lg()`, `ln()` |
| **Special Notation** | `rad()`, `abs()`, `integr()`, `lim()`, `sum()`, `prod()` |
| **General Functions** | `f()`, `g()` |

**Examples:**
- `(x^2+1)/(rad(x)-3)`
- `integr(sin(x)^2)+lim((x+1)/x)`
- `sum(1/i^2)`

## Controls (Formula View)
- **Arrow Keys** — Pan across the rendered formula
- **Space** — Reset view to center
- **ESC** — Save formula to history and return to the main screen

![Formula Preview](assets/poza.jpg)

## Project Structure
```text
├── main.cpp           # Application entry point and window initialization
├── vizualizator.h     # Struct definitions, constants, and function declarations
└── vizualizator.cpp   # UI, parser, expression tree builder, and graphical renderer

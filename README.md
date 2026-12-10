# ShelfSense Core

A multi-shop inventory and GST billing engine written in C++17.

**Status:** Stage 0 (project setup). Work in progress.

## Goal

Keep a shop's stock and money numbers correct even if the power fails mid-sale,
two sales arrive at the same instant, or the shop's internet drops.

## Build and test

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Project layout

```
src/     engine code
tests/   unit tests
docs/    design documents
```

## What is real and what is simulated

Nothing is simulated yet. This section will be kept up to date as the project grows.

## Known limitations

- Early stage: only the money type exists so far.
- Not a legal GST compliance product. Shops must confirm rules with a chartered accountant.

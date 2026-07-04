# Stack Frame Visualizer

**Relic #1 — part of "The Relic of Who I Was"**

One of my earliest deep-dives into how memory actually works under the hood. This program visualizes a computer's call stack in real time — showing local variables, the base pointer, and the return address sitting right next to each other in memory.

Then it does something more interesting: it deliberately overflows a small array until it overwrites the return address itself, demonstrating — safely, on its own memory — the exact mechanism behind classic stack-based buffer overflow vulnerabilities.

This project marks an early point where my curiosity about *how things break* started turning into an actual interest in cybersecurity. It's rough, it's early, but it's real — and it's exactly why it belongs in this collection, you can tell about it's antiqueness by the handwritten report.

**Co-authored with:** Asharab Tariq

---
*Part of the "OmniPotency" journey — starting with where I came from.*

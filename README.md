# K-Electronics

A laptop-only electronics studio. No hardware, no kits: every project runs in free software.

**Portfolio:** https://k-electronics.github.io/k-electronics/portfolio/

**The core idea:** build each project once, then use it four ways.

```
        ┌──────────────┐
        │  1. PROJECT  │  built in Wokwi / KiCad / LTspice / Falstad
        └──────┬───────┘
     ┌─────────┼──────────┬───────────────┐
     ▼         ▼          ▼               ▼
 2. GUIDE   3. VIDEO   4. PORTFOLIO   (later) SERVICES
 (guides/)  (content/) (portfolio/)   proof you can do client work
```

> **Current stage: build and test only.** Nothing in this folder sells anything or takes payments.
> In the UAE you need a licence (for example a freelance permit) before charging anyone.
> Week 4 of the checklist covers finding out which licence suits you.

---

## What goes where

| Folder | What goes in it | Why it's separate |
|---|---|---|
| `projects/` | One sub-folder per project, with all the working files: code, `diagram.json`, KiCad files, LTspice `.asc` files, screenshots. | This is the source of truth. Guides, videos and the portfolio all point back here. |
| `guides/` | Write-ups that turn a finished project into a step-by-step guide. Starts with `GUIDE-TEMPLATE.md`. | A guide is written for a reader, not for you. Keeping it apart stops you editing your working files by accident. |
| `content/` | Video scripts (`content/scripts/`), and later thumbnails and notes on which videos did well. Don't commit the big video files themselves. | Videos are large. Git is made for text, so only scripts and notes live here. |
| `portfolio/` | `index.html`, a one-page website listing your projects. | You can host this free on GitHub Pages later. Clients look here first. |
| `CHECKLIST-4-WEEKS.md` | Your plan for the break, with tick boxes. | Open it every morning. |
| `LICENCE-RESEARCH.md` | A template for finding out which UAE licence you need before you sell anything. | Kept separate so the legal decision has its own record. |

### Naming projects

Use a number, then a short name in lowercase with dashes:

```
projects/01-esp32-temp-monitor/
projects/02-kicad-usb-led-board/
projects/03-whatever-comes-next/
```

The number shows the order you built them in. The dashes stop spaces breaking links and commands.

### What every project folder should contain

- `README.md`: what it is, how to run it, what you learned
- the working files (code, `diagram.json`, `.kicad_pro`, `.asc`, and so on)
- `screenshots/` (optional): images for the guide, the video thumbnail and the portfolio

---

## Free tools used

| Tool | What it does | Where |
|---|---|---|
| Wokwi | Simulates Arduino and ESP32 boards in the browser, with sensors and displays | wokwi.com |
| KiCad | Draws schematics and designs PCBs (printed circuit boards) | kicad.org |
| LTspice | Simulates analogue circuits accurately: filters, power supplies | analog.com (free download) |
| Falstad | Quick visual circuit simulator in the browser, good for explaining ideas | falstad.com/circuit |
| Git and GitHub | Saves versions of your work and shares it publicly | git-scm.com, github.com |
| OBS Studio | Free screen recorder for the videos | obsproject.com |
| Python | For automation jobs later | python.org |

---

## How a project moves through the four parts

1. **Build** it in `projects/NN-name/` and get it working.
2. **Record** a short video using a script in `content/scripts/`.
3. **Watch** which videos people respond to most.
4. **Write** a guide for the most popular project: copy `guides/GUIDE-TEMPLATE.md`.
5. **List** it in `portfolio/index.html`.
6. **Later, with a licence:** sell guides and offer services.

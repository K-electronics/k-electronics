# 4-Week Break Checklist

Tick boxes by changing `[ ]` to `[x]`. Commit to git at the end of each day. That's your progress record.

**Rhythm:** about 3–4 hours a day, 5–6 days a week. Leave one day a week free. It's still a break.

**Rule for every project:** build it → screenshot it → commit it. Then it can become a video, a guide and a portfolio entry later.

---

## Week 1: Learn the tools, build 2 projects

**Goal by Sunday:** 2 working Wokwi projects in `projects/`, and KiCad tutorial started.

### Wokwi
- [ ] Make a free account on wokwi.com
- [ ] Do 2–3 of Wokwi's own example projects (blink, button, potentiometer) to learn the editor
- [ ] Run **Project 01: ESP32 Temperature Monitor** (see `projects/01-esp32-temp-monitor/README.md`)
- [ ] Trigger the alarm by dragging the sensor temperature above 30 °C
- [ ] Change one thing in the code yourself (alarm temperature, screen text, blink speed) and check it works
- [ ] Save it on Wokwi and paste the project link into its README
- [ ] Tidy the wires, take a screenshot, save it in `projects/01-esp32-temp-monitor/screenshots/`
- [ ] Run **Project 03: Reaction Game** (`projects/03-esp32-reaction-game/README.md`), save it on Wokwi, screenshot it
- [ ] Run **Project 04: LED Resistor Toolkit**: `python led_calc.py --supply 5 --color red` and `python -m unittest -v` (`projects/04-led-resistor-toolkit/README.md`)
- [ ] **Build Project 05 completely by yourself**, without copying. This is the one that proves you can do it. Ideas:
  - traffic light with a pedestrian button
  - servo motor controlled by a potentiometer
  - distance meter with an HC-SR04 ultrasonic sensor
- [ ] Give it its own folder (`projects/05-name/`) with a README, the code and `diagram.json`

### KiCad
- [ ] Install KiCad (kicad.org)
- [ ] Start the official "Getting Started in KiCad" tutorial
- [ ] Read `projects/02-kicad-usb-led-board/KICAD-PLAN.md` from start to finish

### Setup
- [ ] Make a GitHub account (choose a professional username: clients will see it)
- [ ] Install OBS Studio and do a 30-second test recording of your screen

---

## Week 2: Post 3–5 short videos, see what gets interest

**Goal by Sunday:** 3–5 videos posted, numbers written down, one "winner" picked.

### Make the videos
- [ ] Record video 1: Temperature Monitor (script: `content/scripts/01-esp32-temp-monitor-60s.md`)
- [ ] Record video 2: Reaction Game (script: `content/scripts/02-esp32-reaction-game-45s.md`)
- [ ] Record video 3: Why LEDs need resistors (script: `content/scripts/03-why-leds-need-resistors-60s.md`)
- [ ] Optional video 4: "My first PCB in KiCad, day 1" (outline: `content/scripts/04-first-pcb-progress-outline.md`)
- [ ] Optional video 5: Project 05, your own build (write the script yourself, copying the layout of the others)

### Post them
- [ ] Choose 1–2 platforms (YouTube Shorts, Instagram Reels, TikTok, LinkedIn). Better to post consistently on one than rarely on four.
- [ ] Post about every second day, not all at once
- [ ] Reply to every comment

### Measure
- [ ] After 48 hours, write views, likes, comments and saves in each script's tracking table
- [ ] Note any comment that asks "how?" or "can you make…?". Those are guide ideas and future client requests.
- [ ] **Sunday:** pick the project with the most interest. Comments and saves count for more than views.

### KiCad
- [ ] Finish the KiCad tutorial
- [ ] Start Project 02: create the project and draw the schematic (KICAD-PLAN steps 1–2)

---

## Week 3: First guide + first KiCad board

**Goal by Sunday:** one finished guide (not for sale yet) and one finished KiCad board with 0 DRC errors.

### Guide
- [ ] If the winner is Project 01, finish the draft in `guides/01-esp32-temp-monitor/GUIDE.md` (to-do list at the top). Otherwise copy `guides/GUIDE-TEMPLATE.md` to `guides/NN-winning-project/GUIDE.md`
- [ ] Fill in every section. Write the troubleshooting section from real problems you hit and questions from comments.
- [ ] Take fresh screenshots for the guide
- [ ] Put the project files in `guides/NN-winning-project/files/`
- [ ] **Test it:** follow your own guide from a blank Wokwi project, exactly as written. Fix anything unclear.
- [ ] Ask a classmate to follow it while you watch without helping. Note where they get stuck and fix it.
- [ ] Export it to PDF
- [ ] **Don't put it up for sale.** Keep it ready for when you have a licence.

### KiCad
- [ ] Finish the schematic, ERC passing (KICAD-PLAN step 2)
- [ ] Board setup, placement and routing (steps 3–5)
- [ ] Ground pour and DRC with 0 errors (steps 6–7)
- [ ] 3D view screenshots, schematic PDF, Gerbers checked in the Gerber Viewer (step 8)
- [ ] Write the project README: what it does, screenshots, what you'd change in v2

---

## Week 4: GitHub, portfolio, licence decision

**Goal by Sunday:** everything public on GitHub, portfolio live, a clear decision on the licence.

### GitHub
- [ ] Create an empty repo on GitHub called `k-electronics` (don't tick "add a README", since you already have one)
- [ ] Connect it and push (GitHub shows you the exact commands after creating the repo)
- [ ] Check every project folder has a README and at least one screenshot
- [ ] Check nothing private is in the repo (no phone number, no personal documents)

### Portfolio
- [ ] Open `portfolio/index.html` and replace `YOUR-GITHUB-USERNAME` everywhere
- [ ] Add a block for every finished project
- [ ] Add your Wokwi project links
- [ ] Turn on GitHub Pages (repo Settings → Pages → branch `main`, folder `/ (root)`)
- [ ] Open the live link on your phone and check it looks right
- [ ] Put the portfolio link in your video profile bios and on LinkedIn

### Licence decision
Find out what you'd need to charge clients legally. Fill in the template in `LICENCE-RESEARCH.md`.

- [ ] List the UAE freelance permit and licence options that fit a student (emirate-level freelance permits and free-zone licences; some have student or youth packages)
- [ ] For each, write down: total cost per year, what activities it covers (does it include **both** selling digital products **and** engineering or IT services?), and how long it takes to get
- [ ] Check whether you need a no-objection letter from your visa sponsor or from RIT Dubai
- [ ] Check whether selling on international platforms changes anything
- [ ] Ask RIT Dubai's career or entrepreneurship office. Universities often know the student routes.
- [ ] **Decide:** get a licence now / wait until after next semester / keep building without one for now
- [ ] Only after a licence is in hand: choose where to sell guides and how to take payment

### Review the month
- [ ] Count: projects built ___, videos posted ___, best video views ___, guides ready ___, PCBs designed ___
- [ ] What worked best? ___
- [ ] What would you drop? ___
- [ ] Plan for the semester: one project every 2 weeks? ___

---

## After the break (ideas, not tasks)

- Project 04: ESP32 sensor breakout PCB in KiCad (the hardware version of Project 01)
- An LTspice series: filters, op-amps, power supplies, explained in 60 seconds each
- A small Python tool (for example a resistor colour-code or LED resistor calculator) to show your automation skills

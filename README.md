# CODEQUEST — Graphical C Quiz Website

A responsive browser-based quiz interface using the same 90-question bank as the original C program.

## Run locally
Open `index.html` in a modern browser. For best results, serve the folder with a local static server:

```bash
python -m http.server 8000
```
Then visit `http://localhost:8000`.

## Deploy online (GitHub Pages)
1. Create a GitHub repository and upload all files in this folder.
2. Open repository **Settings → Pages**.
3. Under Build and deployment, select **Deploy from a branch**.
4. Choose `main` and `/ (root)`, then save.
5. Wait for the Pages URL to appear.

You can also deploy this folder to Netlify or Cloudflare Pages as a static site.

## About the C source
`c_quiz_application.c` is included byte-for-byte unchanged. Browsers do not execute a native C console program directly, so the graphical website uses a JavaScript browser interface with the question bank extracted from the C source. The original C program remains available as the standalone console version; the website is a separate presentation layer, not a compiled execution of the C binary.

## Features
- 90 questions: 30 each for Easy, Medium and Hard
- 10, 15, 20 or 30-question sessions
- Randomized question order
- Responsive layout for desktop and mobile
- No per-question score or correctness reveal
- Final score, percentage, correct and incorrect totals

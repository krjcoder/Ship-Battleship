# Battleship

A live, animated single-player Battleship game that runs entirely in the browser.
Shells drop from the sky onto a 10x10 ocean grid, ships explode and burn, and sunk ships surface on the water.

## Play

Open `index.html` in any modern browser, or play the hosted version on GitHub Pages.

- **Mouse / touch:** click a cell to fire.
- **Keyboard:** arrow keys to aim, Enter or Space to fire.
- **Difficulty:** Easy (50 shells), Normal (40), Hard (30).

## Deploy on GitHub Pages

1. Create a new repository on GitHub.
2. Upload these files (or push them with git):
   ```
   git init
   git add .
   git commit -m "Add Battleship game"
   git branch -M main
   git remote add origin https://github.com/<your-username>/<repo-name>.git
   git push -u origin main
   ```
3. In the repository go to **Settings > Pages**.
4. Under **Build and deployment**, set Source to **Deploy from a branch**, choose branch `main` and folder `/ (root)`, then Save.
5. After a minute your game is live at `https://<your-username>.github.io/<repo-name>/`.

## Notes

- Single file, no build step and no dependencies. Fonts load from Google Fonts and fall back to system fonts offline.
- Sound uses the Web Audio API and starts after your first click.

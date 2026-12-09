const http = require("node:http");
const fs = require("node:fs");
const path = require("node:path");
const { chromium } = require("playwright");

const root = path.resolve("web");
const mime = { ".html": "text/html", ".js": "text/javascript", ".css": "text/css", ".png": "image/png", ".jpg": "image/jpeg", ".svg": "image/svg+xml" };
const server = http.createServer((req, res) => {
  const pathname = decodeURIComponent(new URL(req.url, "http://127.0.0.1").pathname);
  const file = path.resolve(root, "." + pathname);
  if (!file.startsWith(root + path.sep) && file !== root) { res.writeHead(403).end(); return; }
  fs.readFile(file === root ? path.join(root, "3d.html") : file, (err, data) => {
    if (err) { res.writeHead(404).end("Not found"); return; }
    res.writeHead(200, { "content-type": mime[path.extname(file)] || "application/octet-stream" });
    res.end(data);
  });
});

(async () => {
  let browser;
  const failures = [];
  try {
    await new Promise(resolve => server.listen(4173, "127.0.0.1", resolve));
    browser = await chromium.launch({ headless: true, args: ["--no-sandbox", "--enable-webgl", "--ignore-gpu-blocklist"] });
    const page = await browser.newPage({ viewport: { width: 1440, height: 900 } });
    page.on("pageerror", error => failures.push("Browser runtime error: " + error.message));
    page.on("console", msg => { if (msg.type() === "error") failures.push("Console error: " + msg.text()); });
    await page.goto("http://127.0.0.1:4173/3d.html", { waitUntil: "load" });
    await page.waitForTimeout(1200);

    const webgl = await page.locator("#scene").evaluate(canvas => {
      const gl = canvas.getContext("webgl2");
      return !!gl && gl.getParameter(gl.VERSION).includes("WebGL 2");
    });
    if (!webgl) throw new Error("3D game did not initialize a WebGL 2 context.");
    if (!(await page.locator("#start").isVisible())) throw new Error("Character selection/start screen is missing.");

    await page.locator("#maya").click();
    await page.locator("#begin").click();
    await page.waitForTimeout(1800);
    if (await page.locator("#start").isVisible()) throw new Error("Start screen did not close after starting the game.");

    // Capture the real WebGL canvas and HUD from this exact tested source revision.
    // These are genuine browser renders, not hand-drawn or reconstructed illustrations.
    const previewDir = path.resolve("code/Game Previews");
    fs.mkdirSync(previewDir, { recursive: true });
    await page.screenshot({ path: path.join(previewDir, "01-Live-Gameplay-Starting-Home.png") });
    const previewScenes = [
      { file: "02-Live-Gameplay-Costco-Area.png", x: 760, z: -520 },
      { file: "03-Live-Gameplay-North-Las-Vegas-Streets.png", x: 420, z: 220 },
      { file: "04-Live-Gameplay-Starting-Home.png", x: 0, z: 0 }
    ];
    for (const scene of previewScenes) {
      const previewPage = await browser.newPage({ viewport: { width: 1440, height: 900 } });
      await previewPage.addInitScript(({ x, z }) => {
        localStorage.setItem("nvr-save-v2", JSON.stringify({
          x, z, character: "Maya", cash: 600000,
          inventory: ["Tesla key", "Garage-door opener", "Phone", "Costco card"],
          costcoBalance: 600000, ownedCars: ["Purple electric sports car"],
          ownedHomes: ["Starting Home"], items: [], trunk: []
        }));
      }, scene);
      await previewPage.goto("http://127.0.0.1:4173/3d.html", { waitUntil: "load" });
      await previewPage.locator("#begin").click();
      await previewPage.waitForTimeout(1800);
      await previewPage.screenshot({ path: path.join(previewDir, scene.file) });
      await previewPage.close();
    }

    await page.keyboard.press("p");
    await page.waitForTimeout(150);
    if (!(await page.locator("#gamepanel").isVisible())) throw new Error("Phone shortcut did not open the game panel.");
    await page.locator("#closePanel").click();

    await page.keyboard.press("i");
    await page.waitForTimeout(150);
    if (!(await page.locator("#gamepanel").isVisible())) throw new Error("Inventory shortcut did not open the game panel.");
    await page.locator("#closePanel").click();

    await page.keyboard.press("p");
    await page.locator('[data-act="homes"]').click();
    await page.locator('[data-home="0"]').click();
    await page.waitForTimeout(100);
    const propertyOwned = await page.locator("#panelContent").getByText("Desert Modern Home").count();
    if (!propertyOwned) throw new Error("Property purchase flow did not return to the real-estate screen.");
    const cashAfterHome = await page.locator("#cash").textContent();
    if (!cashAfterHome || !cashAfterHome.includes("175,000")) throw new Error("Property purchase did not correctly deduct the $425,000 in-game price.");
    await page.locator("#closePanel").click();

    if (failures.length) throw new Error(failures.join("\\n"));
    console.log("PASS: WebGL 2 initialization, character selection, game start, phone shortcut, inventory shortcut, and browser runtime.");
  } catch (error) {
    console.error("GAME SMOKE TEST FAILED:", error.stack || error.message);
    process.exitCode = 1;
  } finally {
    if (browser) await browser.close();
    server.close();
  }
})();

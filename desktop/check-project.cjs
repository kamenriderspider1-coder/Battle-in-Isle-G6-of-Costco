const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const required = ["web/index.html","web/3d.html","desktop/main.cjs","desktop/check-html.cjs","source/main.c","Makefile"];
for (const file of required) {
  if (!fs.existsSync(file)) throw new Error("Required project file is missing: " + file);
}
for (const file of ["desktop/main.cjs","desktop/check-html.cjs"]) {
  new vm.Script(fs.readFileSync(file, "utf8"), { filename: file });
  console.log(file + ": syntax OK");
}
const html = fs.readFileSync("web/index.html", "utf8");
const game3d = fs.readFileSync("web/3d.html", "utf8");
if (!game3d.includes("webgl2") || !fs.readFileSync("desktop/main.cjs", "utf8").includes("3d.html")) throw new Error("Desktop app is not wired to the WebGL 3D game.");
const refs = [...html.matchAll(/(?:src|href)\s*=\s*["']([^"'#][^"']*)["']/gi)]
  .map(match => match[1])
  .filter(value => !/^(?:https?:|data:|mailto:|javascript:|\/\/)/i.test(value));
for (const ref of refs) {
  const localPath = path.resolve("web", decodeURIComponent(ref.split(/[?#]/)[0]));
  if (!localPath.startsWith(path.resolve("web") + path.sep) && localPath !== path.resolve("web")) {
    throw new Error("HTML resource escapes web directory: " + ref);
  }
  if (!fs.existsSync(localPath)) throw new Error("Missing local HTML resource: " + ref);
}
console.log("Project structure and " + refs.length + " local HTML resource references: OK");

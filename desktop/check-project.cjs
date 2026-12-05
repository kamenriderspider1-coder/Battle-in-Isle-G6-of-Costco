const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const required = ["web/index.html","desktop/main.cjs","desktop/check-html.cjs","source/main.c","Makefile"];
for (const file of required) {
  if (!fs.existsSync(file)) throw new Error("Required project file is missing: " + file);
}
for (const file of ["desktop/main.cjs","desktop/check-html.cjs"]) {
  new vm.Script(fs.readFileSync(file, "utf8"), { filename: file });
  console.log(file + ": syntax OK");
}
const html = fs.readFileSync("web/index.html", "utf8");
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

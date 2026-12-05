const fs = require("node:fs");
const vm = require("node:vm");
const files = ["web/index.html", "web/3d.html"];
let failed = false;
let count = 0;
for (const file of files) {
  if (!fs.existsSync(file)) throw new Error("Required HTML game file is missing: " + file);
  const html = fs.readFileSync(file, "utf8");
  const scripts = html.split("<script>").slice(1).map(part => part.split("</script>")[0]);
  if (scripts.length === 0) throw new Error("No inline JavaScript blocks found in " + file);
  scripts.forEach((script, index) => {
    try { new vm.Script(script, { filename: file + ":inline-script-" + (index + 1) }); console.log(file + ": script " + (index + 1) + " syntax OK"); count++; }
    catch (error) { failed = true; console.error(error.stack || error.message); }
  });
}
if (failed) process.exit(1);
console.log("Validated " + count + " inline JavaScript blocks across " + files.length + " HTML files.");
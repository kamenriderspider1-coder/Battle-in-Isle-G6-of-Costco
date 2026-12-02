const fs = require("node:fs");
const vm = require("node:vm");
const html = fs.readFileSync("web/index.html", "utf8");
const scripts = [...html.matchAll(/<script\b[^>]*>([\s\S]*?)<\/script>/gi)];
if (!scripts.length) throw new Error("No inline JavaScript blocks found in web/index.html");
let failed = false;
scripts.forEach((match, index) => {
  try {
    new vm.Script(match[1], { filename: \`web/index.html:inline-script-\${index + 1}\` });
    console.log(\`Inline script \${index + 1}: syntax OK\`);
  } catch (error) {
    failed = true;
    console.error(\`Inline script \${index + 1}: \${error.message}\`);
  }
});
if (failed) process.exit(1);
console.log(\`Validated \${scripts.length} inline JavaScript blocks.\`);

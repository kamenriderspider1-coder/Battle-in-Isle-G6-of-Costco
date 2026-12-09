const fs = require("node:fs");
const path = require("node:path");
const { spawnSync } = require("node:child_process");

const TARGET_BYTES = 999000000;

function regularFileBytes(root) {
  let total = 0;
  function visit(current) {
    for (const entry of fs.readdirSync(current, { withFileTypes: true })) {
      const fullPath = path.join(current, entry.name);
      if (entry.isDirectory()) visit(fullPath);
      else if (entry.isFile()) total += fs.statSync(fullPath).size;
    }
  }
  visit(root);
  return total;
}

function runCodesign(appPath, verify = false) {
  const args = verify
    ? ["--verify", "--deep", "--strict", "--verbose=2", appPath]
    : ["--force", "--deep", "--sign", "-", appPath];
  const result = spawnSync("codesign", args, { stdio: "inherit" });
  if (result.status !== 0) {
    throw new Error((verify ? "Code-signature verification" : "Ad-hoc signing") + " failed for " + appPath);
  }
}

module.exports = async function afterPack(context) {
  if (context.electronPlatformName !== "darwin") return;

  const productName = context.packager.appInfo.productFilename || "NorthVegasRoam";
  const appPath = path.join(context.appOutDir, productName + ".app");
  const resourcesPath = path.join(appPath, "Contents", "Resources");
  const paddingPath = path.join(resourcesPath, ".northvegasroam-size-lock.bin");

  fs.mkdirSync(resourcesPath, { recursive: true });
  if (!fs.existsSync(paddingPath)) fs.writeFileSync(paddingPath, Buffer.alloc(0));

  // The padding file is an inert resource inside the installed app bundle.
  // Re-sign after each adjustment because the padding resource is part of the signature.
  let matched = false;
  for (let attempt = 0; attempt < 10; attempt += 1) {
    runCodesign(appPath);
    const actualBytes = regularFileBytes(appPath);
    console.log("NorthVegasRoam app bundle size: " + actualBytes + " / " + TARGET_BYTES + " bytes");

    if (actualBytes === TARGET_BYTES) {
      matched = true;
      break;
    }

    const currentPadding = fs.statSync(paddingPath).size;
    const nextPadding = currentPadding + (TARGET_BYTES - actualBytes);
    if (nextPadding < 0) {
      throw new Error("The game files exceed the exact 999,000,000-byte size target before padding.");
    }
    fs.truncateSync(paddingPath, nextPadding);
  }

  if (!matched) {
    runCodesign(appPath);
    const finalBytes = regularFileBytes(appPath);
    if (finalBytes !== TARGET_BYTES) {
      throw new Error("Could not lock the installed game to exactly " + TARGET_BYTES + " bytes; measured " + finalBytes + ".");
    }
  }

  runCodesign(appPath, true);
  const verifiedBytes = regularFileBytes(appPath);
  if (verifiedBytes !== TARGET_BYTES) {
    throw new Error("Final signed app bundle is " + verifiedBytes + " bytes, not exactly " + TARGET_BYTES + ".");
  }
  console.log("Verified exact installed game size: " + verifiedBytes + " bytes.");
};

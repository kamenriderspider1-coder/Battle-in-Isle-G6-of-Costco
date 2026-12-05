const path = require("node:path");
const { spawnSync } = require("node:child_process");

module.exports = async function afterPack(context) {
  if (context.electronPlatformName !== "darwin") return;
  const productName = context.packager.appInfo.productFilename || "NorthVegasRoam";
  const appPath = path.join(context.appOutDir, productName + ".app");
  const sign = spawnSync("codesign", ["--force", "--deep", "--sign", "-", appPath], { stdio: "inherit" });
  if (sign.status !== 0) throw new Error("Ad-hoc signing failed for " + appPath);
  const verify = spawnSync("codesign", ["--verify", "--deep", "--strict", "--verbose=2", appPath], { stdio: "inherit" });
  if (verify.status !== 0) throw new Error("Code-signature verification failed for " + appPath);
  console.log("Ad-hoc code signature created and verified: " + appPath);
};

// Writes update-<platform>.json next to each archive: node scripts/sign.mjs <directory> <version>
// It is what the programs read to update themselves (update.blood).
// UPDATE_KEY is the private key (Ed25519, PEM) of the UPDATE_KEY constant of update.blood.
import { createHash, createPublicKey, sign } from "node:crypto";
import { readdirSync, readFileSync, writeFileSync } from "node:fs";

const [dir, version] = process.argv.slice(2);
if (!/^\d+\.\d+\.\d+$/.test(version)) throw new Error(`not a release version: ${version}`);

const publicKey = createPublicKey(process.env.UPDATE_KEY).export({ format: "der", type: "spki" }).subarray(-32).toString("base64");
const source = readFileSync(new URL("../update.blood", import.meta.url), "utf8");
if (!source.includes(`UPDATE_KEY: str = "${publicKey}"`)) throw new Error("the programs would refuse this release: UPDATE_KEY is not the key of update.blood");

for (const file of readdirSync(dir)) {
  const platform = /^solidping-display-(.+)\.tar\.gz$/.exec(file)?.[1];
  if (!platform) continue;
  const sha256 = createHash("sha256").update(readFileSync(`${dir}/${file}`)).digest("hex");
  const message = `solidping-desktop-display|${platform}|${version}|${sha256}`;
  const signature = sign(null, Buffer.from(message), process.env.UPDATE_KEY).toString("base64");
  writeFileSync(`${dir}/update-${platform}.json`, `${JSON.stringify({ version, sha256, signature })}\n`);
  console.log(`update-${platform}.json`);
}

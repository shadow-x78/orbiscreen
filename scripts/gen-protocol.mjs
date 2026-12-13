import { readFileSync, writeFileSync } from "node:fs";
import { resolve } from "node:path";

const root = resolve(new URL("..", import.meta.url).pathname);
const contract = JSON.parse(readFileSync(resolve(root, "protocol/contract.json"), "utf8"));

function rustString(value) {
  return JSON.stringify(value);
}

function rustBytes(value) {
  return `b"${value}"`;
}

function rustGenerated() {
  const u = contract.udp;
  const w = contract.wt;
  const v = contract.video;
  const f = contract.fec;
  const a = contract.aoa;
  const s = contract.seal;
  const lines = [];
  for (const [name, value] of Object.entries(u.types)) {
    const rustName = `TYPE_${name.replace(/[A-Z]/g, (c) => `_${c}`).toUpperCase()}`;
    lines.push(`pub const ${rustName}: u8 = ${value};`);
  }
  lines.push(`pub const UDP_MAGIC: &[u8; 4] = ${rustBytes(u.magic)};`);
  lines.push(`pub const UDP_SEAL_MAGIC: &[u8; 4] = ${rustBytes(u.sealMagic)};`);
  lines.push(`pub const SEAL_MAGIC: &[u8; 4] = UDP_SEAL_MAGIC;`);
  lines.push(`pub const MAX_FRAME: usize = ${u.maxFrame};`);
  lines.push(`pub const VIDEO_HEADER_LEN: usize = ${u.videoHeaderLen};`);
  lines.push(`pub const UDP_HEADER_LEN: usize = ${u.headerLen};`);
  lines.push(`pub const UDP_PROBE_HEADER_LEN: usize = ${u.probeHeaderLen};`);
  lines.push(`pub const UDP_PING_LEN: usize = ${u.lengths.ping};`);
  lines.push(`pub const UDP_PONG_LEN: usize = ${u.lengths.pong};`);
  lines.push(`pub const UDP_PROBE_ACK_LEN: usize = ${u.lengths.probeAck};`);
  lines.push(`pub const UDP_PMTU_LEN: usize = ${u.lengths.pmtu};`);
  lines.push(`pub const UDP_VIDEO_FLAGS_OFFSET: usize = ${u.videoOffsets.flags};`);
  lines.push(`pub const UDP_VIDEO_SEQ_OFFSET: usize = ${u.videoOffsets.seq};`);
  lines.push(`pub const UDP_VIDEO_FRAG_OFFSET: usize = ${u.videoOffsets.frag};`);
  lines.push(`pub const UDP_VIDEO_FRAGS_OFFSET: usize = ${u.videoOffsets.frags};`);
  lines.push(`pub const UDP_VIDEO_PTS_OFFSET: usize = ${u.videoOffsets.pts};`);
  lines.push(`pub const UDP_VIDEO_SENT_NS_OFFSET: usize = ${u.videoOffsets.sentNs};`);
  lines.push(`pub const VIDEO_FLAG_KEY: u8 = ${u.keyFlag};`);
  lines.push(`pub const WT_VIDEO_PREFIX: usize = ${w.videoPrefix};`);
  lines.push(`pub const WT_DATAGRAM_HEADER: usize = ${w.datagramHeader};`);
  lines.push(`pub const DEFAULT_WT_DATAGRAM: usize = ${w.defaultDatagram};`);
  lines.push(`pub const VIDEO_FRAME_LENGTH_PREFIX_LEN: usize = ${v.lengthPrefix};`);
  lines.push(`pub const VIDEO_FRAME_HEADER_LEN: usize = ${v.headerLen};`);
  lines.push(`pub const VIDEO_FRAME_MAX: usize = ${v.max};`);
  lines.push(`pub const VIDEO_FRAME_TYPE: u8 = ${v.type};`);
  lines.push(`pub const FEC_MAX_DATA_SHARDS: usize = ${f.maxDataShards};`);
  lines.push(`pub const FEC_BLOCK_FLAG: u8 = ${f.blockFlag};`);
  lines.push(`pub const FEC_PARITY_TIER_1: usize = ${f.tier1};`);
  lines.push(`pub const FEC_PARITY_TIER_2: usize = ${f.tier2};`);
  lines.push(`pub const FEC_PARITY_TIER_3: usize = ${f.tier3};`);
  lines.push(`pub const FEC_PARITY_MAX: usize = ${f.maxParity};`);
  for (const [name, value] of Object.entries(a.flags)) {
    const rustName = `FRAME_FLAG_${name.toUpperCase()}`;
    lines.push(`pub const ${rustName}: u8 = ${value};`);
  }
  lines.push(`pub const FRAME_HEADER_LEN: usize = ${a.headerLen};`);
  lines.push(`pub const MAX_PAYLOAD_LEN: usize = ${a.maxFrame};`);
  lines.push(`pub const AOA_MAX_PAYLOAD: usize = MAX_PAYLOAD_LEN - FRAME_HEADER_LEN;`);
  lines.push(`pub const VIDEO_STREAM_ID: u16 = ${a.videoStreamId};`);
  lines.push(`pub const AOA_MAX_STREAM_ID: u16 = ${a.maxStreamId};`);
  lines.push(`pub const SEAL_HEADER_LEN: usize = ${s.headerLen};`);
  lines.push(`pub const SEAL_OVERHEAD: usize = ${s.overhead};`);
  lines.push(`pub const SEAL_KEY_ID_OFFSET: usize = ${s.keyIdOffset};`);
  lines.push(`pub const KEY_ID_LEN: usize = ${s.keyIdLen};`);
  lines.push(`pub const SEAL_NONCE_OFFSET: usize = ${s.nonceOffset};`);
  lines.push(`pub const NONCE_LEN: usize = ${s.nonceLen};`);
  lines.push(`pub const TAG_LEN: usize = ${s.tagLen};`);
  return `${lines.join("\n")}\n`;
}

function jsGenerated() {
  const u = contract.udp;
  const w = contract.wt;
  const v = contract.video;
  const f = contract.fec;
  const lines = [];
  for (const [name, value] of Object.entries(u.types)) {
    const jsName = `TYPE_${name.replace(/[A-Z]/g, (c) => `_${c}`).toUpperCase()}`;
    lines.push(`    const ${jsName} = ${value};`);
  }
  lines.push(`    const MAX_FRAME = ${u.maxFrame};`);
  lines.push(`    const VIDEO_PREFIX = ${w.videoPrefix};`);
  lines.push(`    const DATAGRAM_HEADER = ${w.datagramHeader};`);
  lines.push(`    const DEFAULT_DATAGRAM = ${w.defaultDatagram};`);
  lines.push(`    const VIDEO_FRAME_LENGTH_PREFIX_LEN = ${v.lengthPrefix};`);
  lines.push(`    const VIDEO_FRAME_HEADER_LEN = ${v.headerLen};`);
  lines.push(`    const VIDEO_FRAME_MAX = ${v.max};`);
  lines.push(`    const VIDEO_FRAME_TYPE = ${v.type};`);
  lines.push(`    const FEC_BLOCK_FLAG = 0x${f.blockFlag.toString(16).padStart(2, "0")};`);
  lines.push(`    const PARITY_LADDER = Object.freeze([${f.parityLadder.join(", ")}]);`);
  lines.push(`    const SESSION_HEADER = ${JSON.stringify(contract.headers.session)};`);
  lines.push(`    const CLIENT_KEY_HEADER = ${JSON.stringify(contract.headers.clientKey)};`);
  lines.push(`    const ENDPOINTS = Object.freeze({`);
  const endpointNames = {
    pairStatus: "pairStatus",
    pairRequest: "pairRequest",
    pair: "pair",
    pairApprove: "pairApprove",
    pairDeny: "pairDeny",
    control: "control",
    input: "input",
    audio: "audio",
    audioInputWs: "audioInputWs",
    au: "au",
    idr: "idr",
    session: "session",
    info: "info",
    clock: "clock",
    clientConfig: "clientConfig",
  };
  for (const [pathKey, jsKey] of Object.entries(endpointNames)) {
    lines.push(`        ${jsKey}: ${JSON.stringify(contract.paths[pathKey])},`);
  }
  lines.push(`    });`);
  return `${lines.join("\n")}\n`;
}

function kotlinGenerated() {
  const u = contract.udp;
  const v = contract.video;
  const f = contract.fec;
  const a = contract.aoa;
  const s = contract.seal;
  const lines = ["object Protocol {"];
  lines.push(`    const val UDP_MAGIC = ${JSON.stringify(u.magic)}`);
  lines.push(`    const val SEAL_MAGIC = ${JSON.stringify(u.sealMagic)}`);
  lines.push(`    const val UDP_HEADER_LEN = ${u.headerLen}`);
  for (const [name, value] of Object.entries(u.types)) {
    const kotlinName = `UDP_TYPE_${name.replace(/[A-Z]/g, (c) => `_${c}`).toUpperCase()}`;
    lines.push(`    const val ${kotlinName}: Byte = ${value}`);
  }
  lines.push(`    const val UDP_PING_LEN = ${u.lengths.ping}`);
  lines.push(`    const val UDP_PONG_LEN = ${u.lengths.pong}`);
  lines.push(`    const val UDP_PROBE_ACK_LEN = ${u.lengths.probeAck}`);
  lines.push(`    const val UDP_PMTU_LEN = ${u.lengths.pmtu}`);
  lines.push(`    const val UDP_PROBE_LEN = ${u.probeHeaderLen}`);
  lines.push(`    const val UDP_VIDEO_HEADER_LEN = ${u.videoHeaderLen}`);
  lines.push(`    const val UDP_VIDEO_FLAGS_OFFSET = ${u.videoOffsets.flags}`);
  lines.push(`    const val UDP_VIDEO_SEQ_OFFSET = ${u.videoOffsets.seq}`);
  lines.push(`    const val UDP_VIDEO_FRAG_OFFSET = ${u.videoOffsets.frag}`);
  lines.push(`    const val UDP_VIDEO_FRAGS_OFFSET = ${u.videoOffsets.frags}`);
  lines.push(`    const val UDP_VIDEO_PTS_OFFSET = ${u.videoOffsets.pts}`);
  lines.push(`    const val UDP_VIDEO_SENT_NS_OFFSET = ${u.videoOffsets.sentNs}`);
  lines.push(`    const val VIDEO_FLAG_KEY = ${u.keyFlag}`);
  lines.push(`    const val SEAL_HEADER_LEN = ${s.headerLen}`);
  lines.push(`    const val SEAL_OVERHEAD = ${s.overhead}`);
  lines.push(`    const val SEAL_KEY_ID_OFFSET = ${s.keyIdOffset}`);
  lines.push(`    const val SEAL_KEY_ID_LEN = ${s.keyIdLen}`);
  lines.push(`    const val SEAL_NONCE_OFFSET = ${s.nonceOffset}`);
  lines.push(`    const val SEAL_NONCE_LEN = ${s.nonceLen}`);
  for (const [name, value] of Object.entries(a.flags)) {
    const kotlinName = `AOA_FLAG_${name.toUpperCase()}`;
    lines.push(`    const val ${kotlinName} = ${value}`);
  }
  lines.push(`    const val AOA_HEADER_LEN = ${a.headerLen}`);
  lines.push(`    const val AOA_MAX_FRAME = ${a.maxFrame}`);
  lines.push(`    const val AOA_MAX_PAYLOAD = AOA_MAX_FRAME - AOA_HEADER_LEN`);
  lines.push(`    const val AOA_VIDEO_STREAM_ID: Short = ${a.videoStreamId}`);
  lines.push(`    const val AOA_MAX_STREAM_ID = ${a.maxStreamId}`);
  lines.push(`    const val VIDEO_FRAME_LENGTH_PREFIX_LEN = ${v.lengthPrefix}`);
  lines.push(`    const val VIDEO_FRAME_HEADER_LEN = ${v.headerLen}`);
  lines.push(`    const val VIDEO_FRAME_MAX = ${v.max}`);
  lines.push(`    const val VIDEO_FRAME_TYPE = ${v.type}`);
  lines.push(`    const val FEC_MAX_DATA_SHARDS = ${f.maxDataShards}`);
  lines.push(`    const val FEC_BLOCK_FLAG = 0x${f.blockFlag.toString(16).padStart(2, "0")}`);
  lines.push(`    const val FEC_PARITY_TIER_1 = ${f.tier1}`);
  lines.push(`    const val FEC_PARITY_TIER_2 = ${f.tier2}`);
  lines.push(`    const val FEC_PARITY_TIER_3 = ${f.tier3}`);
  lines.push(`    const val FEC_PARITY_MAX = ${f.maxParity}`);
  const pathNames = {
    stream: "PATH_STREAM",
    au: "PATH_AU",
    audio: "PATH_AUDIO",
    audioInputWs: "PATH_AUDIO_INPUT_WS",
    idr: "PATH_IDR",
    input: "PATH_INPUT",
    inputWs: "PATH_INPUT_WS",
    control: "PATH_CONTROL",
    session: "PATH_SESSION",
    info: "PATH_INFO",
    clock: "PATH_CLOCK",
    health: "PATH_HEALTH",
    udpKey: "PATH_UDP_KEY",
    clientConfig: "PATH_CLIENT_CONFIG",
    pairRequest: "PATH_PAIR_REQUEST",
    pairStatus: "PATH_PAIR_STATUS",
  };
  for (const [pathKey, kotlinName] of Object.entries(pathNames)) {
    lines.push(`    const val ${kotlinName} = ${JSON.stringify(contract.paths[pathKey])}`);
  }
  lines.push(`    const val HEADER_AUTHORIZATION = ${JSON.stringify(contract.headers.authorization)}`);
  lines.push(`    const val HEADER_SESSION = ${JSON.stringify(contract.headers.session)}`);
  lines.push(`    const val HEADER_CLIENT_KEY = ${JSON.stringify(contract.headers.clientKey)}`);
  lines.push(`    const val QUERY_TOKEN = ${JSON.stringify(contract.query.token)}`);
  lines.push(`    const val QUERY_SESSION = ${JSON.stringify(contract.query.session)}`);
  lines.push(`    const val QUERY_KEY = ${JSON.stringify(contract.query.key)}`);
  return `${lines.join("\n")}\n`;
}

function portsGenerated() {
  return `pub const DEFAULT_SIGNALING_PORT: u16 = ${contract.ports.defaultSignaling};
pub const UDP_OFFSET: u16 = ${contract.ports.udpOffset};
pub const HTTPS_OFFSET: u16 = ${contract.ports.httpsOffset};
`;
}

function replaceBetween(file, start, end, replacement) {
  const text = readFileSync(file, "utf8");
  const begin = text.indexOf(start);
  if (begin < 0) throw new Error(`${file}: missing start anchor ${start}`);
  const finish = text.indexOf(end, begin + start.length);
  if (finish < 0) throw new Error(`${file}: missing end anchor ${end}`);
  return text.slice(0, begin) + replacement + text.slice(finish);
}

const outputs = [
  {
    file: resolve(root, "crates/orbiscreen-transport/src/protocol_generated.rs"),
    content: rustGenerated(),
    whole: true,
  },
  {
    file: resolve(root, "clients/web/protocol.js"),
    content: jsGenerated(),
    start: "    const TYPE_VIDEO =",
    end: "    function isHttps() {",
  },
  {
    file: resolve(root, "clients/android/app/src/main/java/com/orbiscreen/android/net/Protocol.kt"),
    content: kotlinGenerated(),
    start: "object Protocol {",
    end: "    fun bearer(",
  },
  {
    file: resolve(root, "crates/orbiscreen-core/src/ports.rs"),
    content: portsGenerated(),
    start: "pub const DEFAULT_SIGNALING_PORT",
    end: "pub fn udp_port",
  },
];

const check = process.argv.includes("--check");
let failures = 0;
for (const output of outputs) {
  const next = output.whole
    ? output.content
    : replaceBetween(output.file, output.start, output.end, output.content);
  let current = "";
  try {
    current = readFileSync(output.file, "utf8");
  } catch (error) {
    if (error.code !== "ENOENT") throw error;
  }
  if (next === current) continue;
  if (check) {
    console.error(`${output.file.replace(`${root}/`, "")}: generated protocol is stale`);
    failures += 1;
  } else {
    writeFileSync(output.file, next);
    console.log(`wrote ${output.file.replace(`${root}/`, "")}`);
  }
}
if (check && failures === 0) console.log("protocol generation is current");
if (check && failures > 0) process.exit(1);

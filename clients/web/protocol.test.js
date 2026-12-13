const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const protocol = require("./protocol.js");

const contract = JSON.parse(fs.readFileSync(path.join(__dirname, "../../protocol/contract.json"), "utf8"));

test("protocol constants match the source contract", () => {
    assert.equal(protocol.TYPE_VIDEO, contract.udp.types.video);
    assert.equal(protocol.TYPE_HELLO, contract.udp.types.hello);
    assert.equal(protocol.TYPE_HELLO_ACK, contract.udp.types.helloAck);
    assert.equal(protocol.TYPE_PING, contract.udp.types.ping);
    assert.equal(protocol.TYPE_PONG, contract.udp.types.pong);
    assert.equal(protocol.TYPE_IDR, contract.udp.types.idr);
    assert.equal(protocol.TYPE_BYE, contract.udp.types.bye);
    assert.equal(protocol.MAX_FRAME, contract.udp.maxFrame);
    assert.equal(protocol.VIDEO_PREFIX, contract.wt.videoPrefix);
    assert.equal(protocol.DATAGRAM_HEADER, contract.wt.datagramHeader);
    assert.equal(protocol.FEC_BLOCK_FLAG, contract.fec.blockFlag);
    assert.deepEqual(protocol.PARITY_LADDER, contract.fec.parityLadder);
});

test("protocol headers and endpoints match the source contract", () => {
    assert.equal(protocol.SESSION_HEADER, contract.headers.session);
    assert.equal(protocol.CLIENT_KEY_HEADER, contract.headers.clientKey);
    assert.deepEqual({ ...protocol.ENDPOINTS }, contract.paths);
});



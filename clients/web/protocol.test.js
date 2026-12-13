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
    assert.equal(protocol.DEFAULT_DATAGRAM, contract.wt.defaultDatagram);
    assert.equal(protocol.FEC_BLOCK_FLAG, contract.fec.blockFlag);
    assert.deepEqual(protocol.PARITY_LADDER, contract.fec.parityLadder);
});

test("protocol headers and endpoints match the source contract", () => {
    assert.equal(protocol.SESSION_HEADER, contract.headers.session);
    assert.equal(protocol.CLIENT_KEY_HEADER, contract.headers.clientKey);
    assert.deepEqual({ ...protocol.ENDPOINTS }, {
        pairStatus: contract.paths.pairStatus,
        pairRequest: contract.paths.pairRequest,
        pair: contract.paths.pair,
        pairApprove: contract.paths.pairApprove,
        pairDeny: contract.paths.pairDeny,
        control: contract.paths.control,
        input: contract.paths.input,
        audio: contract.paths.audio,
        audioInputWs: contract.paths.audioInputWs,
        au: contract.paths.au,
        idr: contract.paths.idr,
        session: contract.paths.session,
        info: contract.paths.info,
        clock: contract.paths.clock,
        clientConfig: contract.paths.clientConfig,
    });
});

test("httpsUrl preserves host, port and path", () => {
    assert.equal(protocol.httpsUrl("192.168.1.5", 8790, "/client/"), "https://192.168.1.5:8790/client/");
    assert.equal(protocol.httpsUrl("fe80::1", 8790, "/x"), "https://[fe80::1]:8790/x");
});

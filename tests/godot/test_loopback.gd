#!/usr/bin/env -S godot --headless --quit-after 10 -s
extends SceneTree

const BIND_IP := "127.0.0.1"
const BASE_PORT := 27099
const MAX_PORT_TRIES := 10
const TIMEOUT_SEC := 5.0

const SERVER_PATH := NodePath("/root/ServerBranch")
const CLIENT_PATH := NodePath("/root/ClientBranch")

var _server_mp := SceneMultiplayer.new()
var _client_mp := SceneMultiplayer.new()
var _server_peer := ENetMultiplayerPeer.new()
var _client_peer := ENetMultiplayerPeer.new()

var _server_root := Node.new()
var _client_root := Node.new()

var _initialized := false
var _active_port := 0
var _client_connected := false
var _server_received := PackedByteArray()
var _client_received := PackedByteArray()
var _elapsed := 0.0
var _finished := false

# Arbitrary binary payloads including null bytes (0x00) and high bytes (0xFF)
var _c2s_payload := PackedByteArray([0x01, 0x00, 0x7F, 0x80, 0xFE, 0xFF])
var _s2c_payload := PackedByteArray([0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x42])


func _setup() -> void:
	_server_root.name = "ServerBranch"
	_client_root.name = "ClientBranch"
	root.add_child(_server_root)
	root.add_child(_client_root)

	# Bind isolated SceneMultiplayer instances using explicit NodePaths
	_server_mp.root_path = SERVER_PATH
	_client_mp.root_path = CLIENT_PATH
	set_multiplayer(_server_mp, SERVER_PATH)
	set_multiplayer(_client_mp, CLIENT_PATH)

	# Restrict binding strictly to loopback (prevents CI firewall prompts)
	_server_peer.set_bind_ip(BIND_IP)

	# Pick an available port in case parallel CI jobs run concurrently
	var srv_err := ERR_CANT_CREATE
	for offset in range(MAX_PORT_TRIES):
		var candidate := BASE_PORT + offset
		srv_err = _server_peer.create_server(candidate)
		if srv_err == OK:
			_active_port = candidate
			break

	if srv_err != OK:
		_fail("Failed to bind loopback server on ports %d-%d (err=%d)" % [
			BASE_PORT, BASE_PORT + MAX_PORT_TRIES - 1, srv_err
		])
		return

	var cli_err := _client_peer.create_client(BIND_IP, _active_port)
	if cli_err != OK:
		_fail("Failed to create loopback client for %s:%d (err=%d)" % [BIND_IP, _active_port, cli_err])
		return

	_server_mp.multiplayer_peer = _server_peer
	_client_mp.multiplayer_peer = _client_peer

	_client_mp.connected_to_server.connect(_on_client_connected)
	_client_mp.connection_failed.connect(func() -> void: _fail("Client connection failed"))
	_server_mp.peer_packet.connect(_on_server_packet)
	_client_mp.peer_packet.connect(_on_client_packet)


func _process(delta: float) -> bool:
	if _finished:
		return true

	# Run setup on the very first frame once SceneTree.root is guaranteed to exist
	if not _initialized:
		_initialized = true
		_setup()
		if _finished:
			return true

	_elapsed += delta
	if _elapsed >= TIMEOUT_SEC:
		_fail("Timed out after %.1fs (port=%d, connected=%s, srv_rx=%dB, cli_rx=%dB)" % [
			TIMEOUT_SEC, _active_port, _client_connected, _server_received.size(), _client_received.size()
		])
		return true

	# Poll both SceneMultiplayer instances explicitly
	if _server_mp.has_multiplayer_peer():
		_server_mp.poll()
	if _client_mp.has_multiplayer_peer():
		_client_mp.poll()

	if _server_received == _c2s_payload and _client_received == _s2c_payload:
		print("[PASS] Loopback raw bytes verified on %s:%d (C->S: %s | S->C: %s)" % [
			BIND_IP, _active_port, _server_received.hex_encode(), _client_received.hex_encode()
		])
		_finish(0)
		return true

	return false


func _on_client_connected() -> void:
	_client_connected = true
	var err := _client_mp.send_bytes(_c2s_payload, 1, MultiplayerPeer.TRANSFER_MODE_RELIABLE)
	if err != OK:
		_fail("Client send_bytes failed (err=%d)" % err)


func _on_server_packet(from_peer_id: int, data: PackedByteArray) -> void:
	_server_received = data
	if _server_received != _c2s_payload:
		_fail("C->S payload mismatch! Expected %s, got %s" % [
			_c2s_payload.hex_encode(), _server_received.hex_encode()
		])
		return

	var err := _server_mp.send_bytes(_s2c_payload, from_peer_id, MultiplayerPeer.TRANSFER_MODE_RELIABLE)
	if err != OK:
		_fail("Server send_bytes failed (err=%d)" % err)


func _on_client_packet(_from_peer_id: int, data: PackedByteArray) -> void:
	_client_received = data
	if _client_received != _s2c_payload:
		_fail("S->C payload mismatch! Expected %s, got %s" % [
			_s2c_payload.hex_encode(), _client_received.hex_encode()
		])


func _fail(reason: String) -> void:
	push_error("[FAIL] " + reason)
	_finish(1)


func _finish(exit_code: int) -> void:
	if _finished:
		return
	_finished = true
	_client_peer.close()
	_server_peer.close()
	quit(exit_code)

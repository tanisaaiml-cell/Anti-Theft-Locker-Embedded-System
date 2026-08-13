from flask import Flask, jsonify, render_template, request
from pathlib import Path
from datetime import datetime, timezone
import json
import threading

app = Flask(__name__)
DATA_FILE = Path(__file__).parent / "data" / "events.json"
lock = threading.Lock()

state = {
    "locked": True,
    "alarm": False,
    "failed_attempts": 0,
    "last_event": "System ready",
    "source": "Demo mode"
}


def now_iso():
    return datetime.now(timezone.utc).isoformat(timespec="seconds")


def load_events():
    if not DATA_FILE.exists():
        return []
    try:
        return json.loads(DATA_FILE.read_text(encoding="utf-8"))
    except Exception:
        return []


def save_events(events):
    DATA_FILE.parent.mkdir(parents=True, exist_ok=True)
    DATA_FILE.write_text(json.dumps(events[-200:], indent=2), encoding="utf-8")


def apply_event(payload, source="Dashboard"):
    event_type = str(payload.get("type", "INFO"))
    message = str(payload.get("message", event_type.replace("_", " ").title()))

    with lock:
        if "attempts" in payload:
            try:
                state["failed_attempts"] = int(payload["attempts"])
            except Exception:
                pass
        if "locked" in payload:
            state["locked"] = bool(payload["locked"])

        if event_type in {"ACCESS_GRANTED", "UNLOCKED"}:
            state["locked"] = False
            state["alarm"] = False
            state["failed_attempts"] = 0
        elif event_type in {"LOCKED", "BOOT"}:
            state["locked"] = True
            if event_type == "BOOT":
                state["alarm"] = False
        elif event_type == "ACCESS_DENIED":
            state["failed_attempts"] = max(state["failed_attempts"], 1)
        elif event_type == "ALARM":
            state["locked"] = True
            state["alarm"] = True
            state["failed_attempts"] = max(state["failed_attempts"], 3)
        elif event_type == "LOCKOUT_END":
            state["locked"] = True
            state["alarm"] = False
            state["failed_attempts"] = 0

        state["last_event"] = message
        state["source"] = source

        events = load_events()
        event = {
            "time": now_iso(),
            "type": event_type,
            "message": message,
            "source": source,
            "locked": state["locked"],
            "failed_attempts": state["failed_attempts"],
            "alarm": state["alarm"]
        }
        events.append(event)
        save_events(events)
        return event


@app.route("/")
def index():
    return render_template("index.html")


@app.get("/api/status")
def api_status():
    return jsonify(state)


@app.get("/api/events")
def api_events():
    return jsonify(load_events()[-30:][::-1])


@app.post("/api/ingest")
def api_ingest():
    payload = request.get_json(silent=True) or {}
    event = apply_event(payload, source="Arduino serial")
    return jsonify({"ok": True, "event": event})


@app.post("/api/simulate/<action>")
def api_simulate(action):
    mapping = {
        "correct": {"type": "ACCESS_GRANTED", "message": "Correct password accepted"},
        "wrong": {"type": "ACCESS_DENIED", "message": "Incorrect password entered", "attempts": min(state["failed_attempts"] + 1, 3)},
        "alarm": {"type": "ALARM", "message": "Three failed attempts - alarm active", "attempts": 3},
        "lock": {"type": "LOCKED", "message": "Locker locked from dashboard demo"},
        "unlock": {"type": "UNLOCKED", "message": "Locker unlocked from dashboard demo"},
        "reset": {"type": "LOCKOUT_END", "message": "Demo state reset"},
    }
    payload = mapping.get(action)
    if payload is None:
        return jsonify({"ok": False, "error": "Unknown action"}), 404
    event = apply_event(payload, source="Dashboard demo")
    return jsonify({"ok": True, "event": event})


if __name__ == "__main__":
    if not DATA_FILE.exists():
        save_events([])
    app.run(host="127.0.0.1", port=5000, debug=True)

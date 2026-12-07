#!/bin/sh
# Local check for OMNIWEAVER — mirrors .github/workflows/omniweaver.yml.
# Usage: sh scripts/omniweaver-check.sh
# Compiles omniweaver.cpp with the same flags as the workflow, then runs
# the same smoke tests. Exits non-zero on the first failure.
# The program writes omniweaver_log.txt / omniweaver_memory.txt /
# omniweaver_archive.txt / omniweaver_learned.txt at runtime, so the
# smoke tests run in a temp directory to keep the repo clean.
set -eu

cd "$(dirname "$0")/.."

echo "Compiling omniweaver.cpp..."
g++ -std=c++17 -Wall -Wextra -o /tmp/omniweaver_check omniweaver.cpp
echo "Compile OK."

RUN_DIR=$(mktemp -d /tmp/omniweaver_check_run.XXXXXX)
trap 'rm -rf "$RUN_DIR" /tmp/omniweaver_check' EXIT
cd "$RUN_DIR"

echo "Smoke test 1: start up, status, and shut down..."
output=$(printf 'status\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "OMNIWEAVER"
echo "$output" | grep -q "Version: 1.2.0"
echo "$output" | grep -q "Core: ONLINE"
echo "$output" | grep -q "Registered systems: 11"
echo "$output" | grep -q "AssistantEngine"
echo "$output" | grep -q "LidarEngine"
echo "$output" | grep -q "CameraEngine"
echo "$output" | grep -q "OmniWeaver shutting down."
echo "Smoke test 1 OK."

echo "Smoke test 2: MathEngine (5 multiply 10)..."
output=$(printf 'calc multiply 5 10\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "Calculation: 5 multiply 10 = 50"
echo "Smoke test 2 OK."

echo "Smoke test 3: MemoryEngine (remember and recall)..."
output=$(printf 'remember test note\nrecall\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "MemoryEngine: Information stored successfully."
echo "$output" | grep -q "test note"
echo "Smoke test 3 OK."

echo "Smoke test 4: AssistantEngine (ask)..."
output=$(printf 'ask what is the three-leg hub\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "71 of 71"
echo "$output" | grep -q "AssistantEngine:"
echo "Smoke test 4a OK."
output=$(printf 'ask what is the airspeed velocity of an unladen swallow\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "I do not know that yet. I will not guess."
echo "Smoke test 4b OK."
output=$(printf 'ask what is the weather today\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "no network in this console build"
echo "Smoke test 4c OK."
output=$(printf 'remember assistant test note\nask what do you remember\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "assistant test note"
echo "Smoke test 4d OK."
output=$(printf 'ask which project is the best\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "FoxMail"
echo "Smoke test 4e OK."
output=$(printf 'ask what can you see\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "lidar"
echo "$output" | grep -q "camera"
echo "Smoke test 4f OK."
output=$(printf 'ask what are the dimensions\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "Physical"
echo "$output" | grep -q "Spiritual"
echo "Smoke test 4g OK."
output=$(printf 'ask what have you learned\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "learn by remembering"
echo "Smoke test 4h OK."

echo "Smoke test 5: Senses (lidar, radar, echo, dimensions, paradigm, camera)..."
output=$(printf 'lidar scan\nlidar scan\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "LidarEngine: 360-degree scan complete."
echo "$output" | grep -q "NE: 3.1 m (object)"
echo "$output" | grep -q "Map refined"
echo "Smoke test 5a OK."
output=$(printf 'lidar map\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "LIDAR MAP"
echo "Smoke test 5b OK."
output=$(printf 'radar sweep\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "DopplerRadarEngine: Radar sweep complete."
echo "$output" | grep -q "approaching"
echo "$output" | grep -q "512 Hz"
echo "Smoke test 5c OK."
output=$(printf 'echo ping\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "EchoEngine: Pulse sent."
echo "$output" | grep -q "the unseen, heard through the wall"
echo "$output" | grep -q "42.6 ms"
echo "Smoke test 5d OK."
output=$(printf 'dimensions list\ndimensions weave 1 6\ndimensions separate 6\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "DimensionsEngine: The isolated levels of reality."
echo "$output" | grep -q "Physical"
echo "$output" | grep -q "Spiritual"
echo "$output" | grep -q "woven together"
echo "$output" | grep -q "stands alone again"
echo "Smoke test 5e OK."
output=$(printf 'paradigm read the market decides the price\nparadigm read God is love\nquit\n' | /tmp/omniweaver_check)
echo "$output" | grep -q "Paradigm: Material"
echo "$output" | grep -q "Assumption: Value is what can be priced."
echo "$output" | grep -q "Paradigm: Spiritual"
echo "Smoke test 5f OK."
echo 'iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mP8z8BQDwAEhQGAhKmMIQAAAABJRU5ErkJggg==' | base64 -d > "$RUN_DIR/frame.png"
output=$(printf 'camera status\ncamera capture %s/frame.png\ncamera see\nquit\n' "$RUN_DIR" | /tmp/omniweaver_check)
echo "$output" | grep -q "Camera sense ONLINE"
echo "$output" | grep -q "Format: PNG"
echo "$output" | grep -q "Size: 1 x 1"
echo "$output" | grep -q "Last frame seen"
echo "Smoke test 5g OK."

echo "All OMNIWEAVER checks passed."

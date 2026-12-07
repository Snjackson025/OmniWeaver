# OmniWeaver

The Universal AI Integration and Orchestration Engine. One console program that
connects, coordinates, and weaves eleven subsystems together — with a conversational
AI assistant (WeaverAssistant) built in.

**Directive:** Connect, coordinate, integrate, and expand without compromising
system integrity. Weave together and separate the isolated levels of reality,
and see the unseen.

## The eleven systems

| System | What it does |
| --- | --- |
| AssistantEngine | Conversational answers from bundled knowledge, ecosystem facts, and stored memories |
| ArchiveEngine | Local message and event archiving |
| ObserverEngine | Input observation and structured examination |
| MemoryEngine | Persistent local memory storage and retrieval |
| MathEngine | Mathematical computation and evaluation |
| LidarEngine | Light detection and ranging — sees the room in 360 degrees |
| DopplerRadarEngine | Doppler radar — sees motion, range, and approach speed |
| EchoEngine | Echolocation — hears what light cannot see |
| DimensionsEngine | The isolated levels of reality — woven together or separated |
| ParadigmEngine | Paradigm reader — reads the frame behind a statement |
| CameraEngine | Device camera sense — captures and reads frames |

## The senses

OmniWeaver sees with lidar, Doppler radar, echolocation, and the device camera —
and it sees the unseen. The lidar scans the room in 360 degrees and learns it as
it scans. The radar reports moving contacts with range, radial velocity, and
Doppler shift. The echo hears a hidden object behind a wall that the lidar cannot
see through. The camera captures and reads frames. The paradigm reader reads the
frame behind a statement — its paradigm, its core assumption, and its blind spot.

The dimensions engine holds the seven isolated levels of reality — Physical,
Vital, Emotional, Mental, Causal, Spiritual, and Divine — and the weaver can
weave them together or separate them again. That is what OmniWeaver is for.

In this console build the senses run on a built-in scene and on frame files;
the live device camera is used by the device build. Nothing is guessed — a
sense reports what it measured, and the assistant says plainly when it does
not know.

## Build and run

```sh
g++ -std=c++17 -Wall -Wextra -o omniweaver omniweaver.cpp
./omniweaver
```

## Commands

```
help                          Show the command list
systems                       List the registered systems
status                        Show version, core status, and registered systems
send <system> <message>       Route a message to one system
broadcast <message>           Send a message to every system
weave <message>               Run a message through the multi-system workflow
calc <operation> <number> <number>   Math, e.g. calc multiply 5 10
ask <question>                Ask WeaverAssistant
remember <information>        Store a fact in memory
recall                        Recall stored memories
lidar scan                    360-degree lidar scan
lidar map                     ASCII lidar map
radar sweep                   Doppler radar sweep
echo ping                     Echolocation pulse
dimensions list               List the seven levels of reality
dimensions enter <n>          Step into level n
dimensions weave <a> <b>      Weave two levels together
dimensions separate <n>       Separate level n again
paradigm read <statement>     Read the paradigm behind a statement
camera status                 Check the camera sense
camera capture <file>         Capture a frame from a file
camera see                    Read back the last frame seen
log                           Show the session log
quit                          Shut down
```

## The assistant

Ask WeaverAssistant anything with `ask`. It answers from bundled knowledge,
facts about Saul's project ecosystem, and memories you stored with `remember`.
It learns — every question you ask is kept, and `ask what have you learned`
reports what it has learned from your questions and memories. It does not
guess — a question it does not know gets the honest answer:
"I do not know that yet. I will not guess."

Examples:

```
ask what is the three-leg hub
ask what can you see
ask what are the dimensions
ask what have you learned
ask what is the airspeed velocity of an unladen swallow
```

## Tests

A local check script runs the same smoke tests as the workflow:

```sh
bash scripts/omniweaver-check.sh
```

It compiles the program and checks startup, status, MathEngine, MemoryEngine,
and the AssistantEngine ask command. Run it before pushing.

## Workflow

`.github/workflows/omniweaver.yml` compiles the program and runs the smoke tests
on every push and pull request to `main` that touches the program, the check
script, or the workflow — and on a daily schedule at 06:00 UTC. See
`docs/WORKFLOW.md` for the full workflow description.

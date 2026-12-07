# OmniWeaver

The Universal AI Integration and Orchestration Engine. One console program that
connects, coordinates, and weaves five subsystems together — with a conversational
AI assistant (WeaverAssistant) built in.

**Directive:** Connect, coordinate, integrate, and expand without compromising
system integrity.

## The five systems

| System | What it does |
| --- | --- |
| AssistantEngine | Conversational answers from bundled knowledge, ecosystem facts, and stored memories |
| ArchiveEngine | Local message and event archiving |
| ObserverEngine | Input observation and structured examination |
| MemoryEngine | Persistent local memory storage and retrieval |
| MathEngine | Mathematical computation and evaluation |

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
log                           Show the session log
quit                          Shut down
```

## The assistant

Ask WeaverAssistant anything with `ask`. It answers from bundled knowledge,
facts about Saul's project ecosystem, and memories you stored with `remember`.
It does not guess — a question it does not know gets the honest answer:
"I do not know that yet. I will not guess."

Examples:

```
ask what is the three-leg hub
ask what is the airspeed velocity of an unladen swallow
ask what is the weather today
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

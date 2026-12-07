#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>

// ================================================
// OMNIWEAVER
// Universal AI Integration & Orchestration Engine
// ================================================

namespace OmniCore
{
    const std::string VERSION = "1.1.0";

    const std::string DIRECTIVE =
        "Connect, coordinate, integrate, and expand "
        "without compromising system integrity.";
}

// Lowercase helper shared by the conversational subsystems.

std::string LowerText(const std::string& input)
{
    std::string lower = input;

    std::transform(
        lower.begin(),
        lower.end(),
        lower.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    return lower;
}

// ================================================
// TIME UTILITY
// ================================================

std::string CurrentTime()
{
    std::time_t now = std::time(nullptr);
    std::tm local{};

#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif

    std::ostringstream output;

    output << std::put_time(
        &local, "%Y-%m-%d %H:%M:%S"
    );

    return output.str();
}

// ================================================
// MESSAGE STRUCTURE
// ================================================

struct WeaverMessage
{
    std::string sender;
    std::string recipient;
    std::string payload;
    std::string timestamp;
};

// ================================================
// ACTIVITY LOGGER
// ================================================

class WeaverLogger
{
private:
    std::string filename = "omniweaver_log.txt";

public:
    void Record(const std::string& event)
    {
        std::ofstream file(filename, std::ios::app);

        if (file)
        {
            file << "[" << CurrentTime() << "] "
                 << event << "\n";
        }
    }

    void Display()
    {
        std::ifstream file(filename);

        if (!file)
        {
            std::cout << "\nNo activity recorded.\n";
            return;
        }

        std::string line;

        std::cout << "\n========== ACTIVITY LOG ==========\n";

        while (std::getline(file, line))
        {
            std::cout << line << "\n";
        }
    }
};

// ================================================
// SUBSYSTEM INTERFACE
// ================================================

class IWeaverSubsystem
{
public:
    virtual ~IWeaverSubsystem() = default;

    virtual std::string Name() const = 0;

    virtual std::string Description() const = 0;

    virtual std::string Process(
        const std::string& input
    ) = 0;

    virtual bool IsOperational() const
    {
        return true;
    }
};

// ================================================
// MATHEMATICAL SUBSYSTEM
// ================================================

class WeaverMath : public IWeaverSubsystem
{
public:

    std::string Name() const override
    {
        return "MathEngine";
    }

    std::string Description() const override
    {
        return "Mathematical computation and evaluation.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::istringstream stream(input);

        std::string operation;
        double a, b;

        stream >> operation;

        if (operation != "add" &&
            operation != "subtract" &&
            operation != "multiply" &&
            operation != "divide")
        {
            return "MathEngine: Unknown operation. "
                   "Use add, subtract, multiply, or divide.";
        }

        if (!(stream >> a >> b))
        {
            return "MathEngine: Invalid input. "
                   "Example: multiply 5 10";
        }

        double result = 0.0;

        if (operation == "add")
        {
            result = a + b;
        }
        else if (operation == "subtract")
        {
            result = a - b;
        }
        else if (operation == "multiply")
        {
            result = a * b;
        }
        else if (operation == "divide")
        {
            if (b == 0.0)
                return "MathEngine: Division by zero rejected.";

            result = a / b;
        }

        std::ostringstream output;

        output << std::setprecision(12)
               << "Calculation: " << a << " "
               << operation << " " << b
               << " = " << result;

        return output.str();
    }
};

// ================================================
// PERSISTENT MEMORY SUBSYSTEM
// ================================================

class WeaverMemory : public IWeaverSubsystem
{
private:
    std::string filename = "omniweaver_memory.txt";

public:

    std::string Name() const override
    {
        return "MemoryEngine";
    }

    std::string Description() const override
    {
        return "Persistent local memory storage and retrieval.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        if (input.rfind("remember ", 0) == 0)
        {
            std::string information =
                input.substr(9);

            if (information.empty())
                return "MemoryEngine: Nothing to save.";

            std::ofstream file(
                filename,
                std::ios::app
            );

            if (!file)
                return "MemoryEngine: Storage unavailable.";

            file << "[" << CurrentTime() << "] "
                 << information << "\n";

            return "MemoryEngine: Information stored successfully.";
        }

        if (input == "recall")
        {
            std::ifstream file(filename);

            if (!file)
                return "MemoryEngine: No stored memories found.";

            std::ostringstream output;
            std::string line;

            output << "\nStored memories:\n";

            while (std::getline(file, line))
            {
                output << line << "\n";
            }

            return output.str();
        }

        return "MemoryEngine: Commands are remember and recall.";
    }
};

// ================================================
// CONVERSATIONAL ASSISTANT SUBSYSTEM
// ================================================
// Answers questions from a bundled knowledge base: what OmniWeaver
// is, what each subsystem does, and Saul's whole ecosystem. It has
// opinions, it reads the memories the MemoryEngine stored (the same
// omniweaver_memory.txt file, so it remembers across sessions), and
// it never guesses: anything it does not know is answered with
// "I do not know that yet. I will not guess."
// This is a standard-library-only console program with no network,
// so there is no live news or weather here — the assistant says
// that plainly instead of inventing headlines or forecasts.

class WeaverAssistant : public IWeaverSubsystem
{
private:

    std::string memoryFile = "omniweaver_memory.txt";

    struct KnowledgeEntry
    {
        std::vector<std::string> keywords;
        std::string answer;
    };

    static const std::vector<KnowledgeEntry>& Knowledge()
    {
        static const std::vector<KnowledgeEntry> entries =
        {
            {
                {"who are you", "what are you", "your name",
                 "introduce yourself"},
                "I am the OmniWeaver assistant, the conversational side "
                "of OmniWeaver — Saul's universal AI integration and "
                "orchestration engine. I connect subsystems, route "
                "messages between them, and answer questions from my "
                "bundled knowledge and from what you asked me to "
                "remember."
            },
            {
                {"what is omniweaver", "what do you do",
                 "what does omniweaver do"},
                "OmniWeaver connects, coordinates, and integrates "
                "systems without compromising system integrity. It "
                "registers subsystems — Math, Memory, Observer, Archive, "
                "and me, the Assistant — routes messages between them, "
                "broadcasts to all of them, and runs multi-system "
                "workflows with the weave command."
            },
            {
                {"systems", "subsystem"},
                "The registered systems are MathEngine (add, subtract, "
                "multiply, divide), MemoryEngine (remember and recall, "
                "stored in omniweaver_memory.txt), ObserverEngine "
                "(examines input), ArchiveEngine (archives events), and "
                "AssistantEngine (me — I answer questions)."
            },
            {
                {"math", "calculate", "calculation"},
                "Send a calculation with calc, for example "
                "calc multiply 5 10. The MathEngine handles add, "
                "subtract, multiply, and divide, and refuses division "
                "by zero."
            },
            {
                {"remember", "memory"},
                "Use remember followed by the information, for example "
                "remember Saul prefers the evening run. It is stored in "
                "omniweaver_memory.txt and survives between sessions. "
                "Use recall to read it back, or ask me what I remember."
            },
            {
                {"foxmail"},
                "FoxMail is Saul's real, full-capable internet email "
                "and calendar system, like Outlook — Work, Personal, "
                "and Professional inboxes, multiple accounts, IMAP, "
                "signatures, auto-reply, and the Foxmail AI assistant "
                "inside. It is the polish bar for Saul's programs."
            },
            {
                {"call-vars", "callvars", "black fox"},
                "CALL-VARS is Saul's black fox AI assistant — it talks, "
                "listens, remembers, does FoxMath and FoxMail, and "
                "moves in 3D to 7D space. The Android version is "
                "Call_VarsAI14."
            },
            {
                {"three-leg hub", "three leg hub", "hub"},
                "The three-leg hub is one screen for all three legs of "
                "Saul's code: Leg 1, his C++ projects; Leg 2, the "
                "Python runner that runs them side by side; Leg 3, the "
                "C# mimics. The last full run on November 29, 2026 "
                "passed 71 of 71."
            },
            {
                {"2ndopinionaidr", "second opinion", "aidr"},
                "2ndOpinionAIDR is Saul's medical second-opinion "
                "system — it organizes a patient's medical information "
                "into a structured report for clinician review. It "
                "never diagnoses or prescribes."
            },
            {
                {"call_varsai14", "call varsai14", "android"},
                "Call_VarsAI14 is the triangle and VR C++ project "
                "turned into a real Android app — a talking character "
                "with voice, memory, 3D to 7D space, camera vision, and "
                "live news and weather. It is built to make JARVIS "
                "pale in comparison."
            },
            {
                {"geofence"},
                "GeoFenceAI is Saul's geographical advertisement "
                "engine — it plays ads and commercials inside a square "
                "radius, with circle, square, and triangle fences."
            },
            {
                {"websiteengineering", "website engineering", "architect"},
                "WebsiteEngineeringSite is Saul's website engineering "
                "project, with the Architect AI character inside."
            },
            {
                {"ascension"},
                "The Ascension Engine is one of Saul's C++ projects, "
                "with its own AscensionCharacter AI inside."
            },
            {
                {"new jerusalem"},
                "New Jerusalem AI is Saul's knowledge, inquiry, "
                "reasoning, reflection, and chronology system, with its "
                "own KnowledgeCharacter AI inside."
            },
            {
                {"blacklaw"},
                "BlackLawAI is Saul's legal intelligence and "
                "case-analysis engine — it organizes a case into facts, "
                "issues, evidence, and timelines, and answers questions "
                "about rights, evidence, and cases."
            },
            {
                {"who built you", "who made you", "who is saul",
                 "about saul"},
                "Saul built me. He started learning code in 2026 and "
                "has built a portfolio of standalone programs — FoxMail, "
                "CALL-VARS, the three-leg hub, 2ndOpinionAIDR, and more "
                "— each in its own GitHub repository with its own "
                "workflow."
            },
            {
                {"best project", "which project is the best",
                 "favourite project", "favorite project", "showcase"},
                "In my opinion, FoxMail is the showcase — it is the "
                "polish bar everything else is measured against. "
                "CALL-VARS is the most ambitious character, and the "
                "three-leg hub is the best proof of the whole portfolio "
                "working together: 71 of 71 passing."
            },
            {
                {"how should i integrate", "best way to integrate",
                 "opinion"},
                "In my opinion, the right way to integrate is one "
                "subsystem at a time, each registered on its own, with "
                "its own name and description, and the core routing "
                "messages between them — never by merging the systems "
                "into one. That is the directive: connect, coordinate, "
                "and expand without compromising system integrity."
            },
        };

        return entries;
    }

    std::string RecallMemories() const
    {
        std::ifstream file(memoryFile);

        if (!file)
            return "AssistantEngine: I have not remembered "
                   "anything yet.";

        std::ostringstream output;
        std::string line;
        bool any = false;

        output << "AssistantEngine: Here is what I remember:\n";

        while (std::getline(file, line))
        {
            if (line.empty())
                continue;

            output << line << "\n";
            any = true;
        }

        if (!any)
            return "AssistantEngine: I have not remembered "
                   "anything yet.";

        return output.str();
    }

public:

    std::string Name() const override
    {
        return "AssistantEngine";
    }

    std::string Description() const override
    {
        return "Conversational answers from bundled knowledge, "
               "ecosystem facts, and stored memories.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        if (input.empty())
            return "AssistantEngine: Ask me a question — about "
                   "OmniWeaver, a subsystem, or Saul's projects.";

        std::string lower = LowerText(input);

        if (lower == "what do you remember" ||
            lower == "what do you remember about me" ||
            lower.rfind("recall", 0) == 0)
        {
            return RecallMemories();
        }

        if (lower.rfind("what time", 0) == 0 ||
            lower.rfind("what is the time", 0) == 0)
        {
            return "AssistantEngine: The current time is "
                   + CurrentTime() + ".";
        }

        if (lower.find("weather") != std::string::npos)
        {
            return "AssistantEngine: I have no network in this "
                   "console build, so I cannot fetch live weather — "
                   "and I will not guess it. I do not know that yet. "
                   "I will not guess.";
        }

        if (lower.find("news") != std::string::npos ||
            lower.find("headline") != std::string::npos)
        {
            return "AssistantEngine: I have no live news feed in "
                   "this build, so I will not invent headlines. Ask "
                   "me about OmniWeaver, a subsystem, or Saul's "
                   "projects instead.";
        }

        int bestScore = 0;
        const std::string* bestAnswer = nullptr;

        for (const auto& entry : Knowledge())
        {
            int score = 0;

            for (const auto& keyword : entry.keywords)
            {
                if (lower.find(keyword) != std::string::npos)
                    ++score;
            }

            if (score > bestScore)
            {
                bestScore = score;
                bestAnswer = &entry.answer;
            }
        }

        if (bestAnswer != nullptr)
            return "AssistantEngine: " + *bestAnswer;

        return "AssistantEngine: I do not know that yet. "
               "I will not guess.";
    }
};

// ================================================
// OBSERVER SUBSYSTEM
// ================================================

class WeaverObserver : public IWeaverSubsystem
{
public:

    std::string Name() const override
    {
        return "ObserverEngine";
    }

    std::string Description() const override
    {
        return "Input observation and structured examination.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        if (input.empty())
            return "ObserverEngine: No input received.";

        std::ostringstream output;

        output << "ObserverEngine Report\n";
        output << "---------------------\n";

        output << "Input length: "
               << input.length() << " characters\n";

        output << "Word count: ";

        std::istringstream words(input);
        std::string word;
        int count = 0;

        while (words >> word)
            ++count;

        output << count << "\n";

        output << "Observation: Input received and "
                  "ready for further processing.";

        return output.str();
    }
};

// ================================================
// ARCHIVE SUBSYSTEM
// ================================================

class WeaverArchive : public IWeaverSubsystem
{
private:
    std::string filename = "omniweaver_archive.txt";

public:

    std::string Name() const override
    {
        return "ArchiveEngine";
    }

    std::string Description() const override
    {
        return "Local message and event archiving.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::ofstream file(filename, std::ios::app);

        if (!file)
            return "ArchiveEngine: Unable to access archive.";

        file << "[" << CurrentTime() << "] "
             << input << "\n";

        return "ArchiveEngine: Event archived.";
    }
};

// ================================================
// OMNIWEAVER CORE
// ================================================

class OmniWeaver
{
private:

    std::unordered_map<
        std::string,
        std::unique_ptr<IWeaverSubsystem>
    > subsystems;

    std::vector<WeaverMessage> messageHistory;

    WeaverLogger logger;

    bool running = false;

    int totalMessages = 0;

    // --------------------------------------------
    // REGISTER SUBSYSTEM
    // --------------------------------------------

    void Register(
        std::unique_ptr<IWeaverSubsystem> subsystem
    )
    {
        std::string name = subsystem->Name();

        if (subsystems.find(name) != subsystems.end())
            return;

        logger.Record("Registered subsystem: " + name);

        subsystems.emplace(
            name,
            std::move(subsystem)
        );
    }

    // --------------------------------------------
    // ROUTE MESSAGE
    // --------------------------------------------

    std::string Route(
        const std::string& destination,
        const std::string& payload
    )
    {
        auto found = subsystems.find(destination);

        if (found == subsystems.end())
        {
            return "OmniWeaver: Subsystem not found: "
                   + destination;
        }

        if (!found->second->IsOperational())
        {
            return "OmniWeaver: Subsystem unavailable.";
        }

        WeaverMessage message;

        message.sender = "OmniWeaver";
        message.recipient = destination;
        message.payload = payload;
        message.timestamp = CurrentTime();

        messageHistory.push_back(message);
        ++totalMessages;

        logger.Record(
            "Message routed to " + destination
        );

        return found->second->Process(payload);
    }

    // --------------------------------------------
    // BROADCAST MESSAGE
    // --------------------------------------------

    void Broadcast(const std::string& payload)
    {
        std::cout << "\n========== BROADCAST ==========\n";

        for (auto& item : subsystems)
        {
            std::cout << "\n[" << item.first << "]\n";

            std::cout << item.second->Process(payload)
                      << "\n";

            ++totalMessages;
        }

        logger.Record("Broadcast completed.");
    }

    // --------------------------------------------
    // SYSTEM DISCOVERY
    // --------------------------------------------

    void DiscoverSystems()
    {
        std::cout << "\n========== REGISTERED SYSTEMS ==========\n";

        for (const auto& item : subsystems)
        {
            std::cout << "\nSystem: "
                      << item.second->Name();

            std::cout << "\nDescription: "
                      << item.second->Description();

            std::cout << "\nStatus: "
                      << (item.second->IsOperational()
                          ? "OPERATIONAL"
                          : "OFFLINE");

            std::cout << "\n";
        }
    }

    // --------------------------------------------
    // SYSTEM STATUS
    // --------------------------------------------

    void Status()
    {
        std::cout << "\n========== OMNIWEAVER STATUS ==========\n";

        std::cout << "Version: "
                  << OmniCore::VERSION << "\n";

        std::cout << "Core: ONLINE\n";

        std::cout << "Registered systems: "
                  << subsystems.size() << "\n";

        std::cout << "Messages processed: "
                  << totalMessages << "\n";

        std::cout << "Stored session messages: "
                  << messageHistory.size() << "\n";

        std::cout << "Timestamp: "
                  << CurrentTime() << "\n";

        DiscoverSystems();
    }

    // --------------------------------------------
    // WORKFLOW ORCHESTRATION
    // --------------------------------------------

    void ExecuteWorkflow(const std::string& input)
    {
        std::cout << "\n========== WEAVER WORKFLOW ==========\n";

        std::cout << "\nStep 1: Observer examination\n";

        std::cout << Route(
            "ObserverEngine",
            input
        ) << "\n";

        std::cout << "\nStep 2: Archive event\n";

        std::cout << Route(
            "ArchiveEngine",
            "Workflow input: " + input
        ) << "\n";

        std::cout << "\nStep 3: Memory storage\n";

        std::cout << Route(
            "MemoryEngine",
            "remember Workflow input: " + input
        ) << "\n";

        std::cout << "\nWorkflow completed.\n";

        logger.Record("Multi-system workflow completed.");
    }

    // --------------------------------------------
    // HELP
    // --------------------------------------------

    void Help()
    {
        std::cout << "\n========== OMNIWEAVER COMMANDS ==========\n";

        std::cout << "help\n";
        std::cout << "systems\n";
        std::cout << "status\n";
        std::cout << "send <system> <message>\n";
        std::cout << "broadcast <message>\n";
        std::cout << "weave <message>\n";
        std::cout << "calc <operation> <number> <number>\n";
        std::cout << "ask <question>\n";
        std::cout << "remember <information>\n";
        std::cout << "recall\n";
        std::cout << "log\n";
        std::cout << "quit\n";

        std::cout << "\nAvailable systems:\n";

        std::cout << "MathEngine\n";
        std::cout << "MemoryEngine\n";
        std::cout << "ObserverEngine\n";
        std::cout << "ArchiveEngine\n";
        std::cout << "AssistantEngine\n";
    }

    // --------------------------------------------
    // COMMAND PROCESSOR
    // --------------------------------------------

    void ProcessCommand(const std::string& command)
    {
        std::istringstream stream(command);

        std::string action;

        stream >> action;

        std::string payload;

        std::getline(stream, payload);

        if (!payload.empty() && payload[0] == ' ')
            payload.erase(0, 1);

        if (action == "help")
        {
            Help();
        }
        else if (action == "systems")
        {
            DiscoverSystems();
        }
        else if (action == "status")
        {
            Status();
        }
        else if (action == "send")
        {
            std::istringstream messageStream(payload);

            std::string destination;

            messageStream >> destination;

            std::string message;

            std::getline(messageStream, message);

            if (!message.empty() && message[0] == ' ')
                message.erase(0, 1);

            if (destination.empty() || message.empty())
            {
                std::cout << "Usage: send <system> <message>\n";
                return;
            }

            std::cout << "\n"
                      << Route(destination, message)
                      << "\n";
        }
        else if (action == "broadcast")
        {
            if (payload.empty())
            {
                std::cout << "Broadcast requires a message.\n";
                return;
            }

            Broadcast(payload);
        }
        else if (action == "weave")
        {
            if (payload.empty())
            {
                std::cout << "Weave requires an input.\n";
                return;
            }

            ExecuteWorkflow(payload);
        }
        else if (action == "calc")
        {
            std::cout << "\n"
                      << Route("MathEngine", payload)
                      << "\n";
        }
        else if (action == "ask")
        {
            if (payload.empty())
            {
                std::cout << "Ask requires a question.\n";
                return;
            }

            std::cout << "\n"
                      << Route("AssistantEngine", payload)
                      << "\n";
        }
        else if (action == "remember")
        {
            std::cout << "\n"
                      << Route(
                          "MemoryEngine",
                          "remember " + payload
                      )
                      << "\n";
        }
        else if (action == "recall")
        {
            std::cout << "\n"
                      << Route("MemoryEngine", "recall")
                      << "\n";
        }
        else if (action == "log")
        {
            logger.Display();
        }
        else if (action == "quit")
        {
            std::cout << "\nOmniWeaver shutting down.\n";

            logger.Record("OmniWeaver shutdown.");

            running = false;
        }
        else if (action.empty())
        {
            return;
        }
        else
        {
            std::cout << "\nUnknown command. Type help.\n";
        }
    }

public:

    // --------------------------------------------
    // CONSTRUCTOR
    // --------------------------------------------

    OmniWeaver()
    {
        Register(std::make_unique<WeaverMath>());

        Register(std::make_unique<WeaverMemory>());

        Register(std::make_unique<WeaverObserver>());

        Register(std::make_unique<WeaverArchive>());

        Register(std::make_unique<WeaverAssistant>());
    }

    // --------------------------------------------
    // INITIALIZATION
    // --------------------------------------------

    void Initialize()
    {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "              OMNIWEAVER\n";
        std::cout << "       UNIVERSAL INTEGRATION CORE\n";
        std::cout << "========================================\n";

        std::cout << "\nVersion: "
                  << OmniCore::VERSION << "\n";

        std::cout << "\nDirective:\n"
                  << OmniCore::DIRECTIVE << "\n";

        std::cout << "\nInitializing subsystems...\n";

        DiscoverSystems();

        std::cout << "\nAll registered subsystems initialized.\n";

        logger.Record("OmniWeaver initialized.");

        running = true;
    }

    // --------------------------------------------
    // MAIN EXECUTION LOOP
    // --------------------------------------------

    void Run()
    {
        Initialize();

        std::string command;

        while (running)
        {
            std::cout << "\nOMNIWEAVER > ";

            if (!std::getline(std::cin, command))
                break;

            ProcessCommand(command);
        }

        std::cout << "\nCore execution terminated.\n";
    }
};

// ================================================
// APPLICATION ENTRY POINT
// ================================================

int main()
{
    try
    {
        OmniWeaver weaver;

        weaver.Run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "\nCritical error: "
                  << error.what() << "\n";

        return 1;
    }

    return 0;
}

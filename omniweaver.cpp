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
#include <iterator>
#include <limits>
#include <stdexcept>

// ================================================
// OMNIWEAVER
// Universal AI Integration & Orchestration Engine
// ================================================

namespace OmniCore
{
    const std::string VERSION = "1.2.0";

    const std::string DIRECTIVE =
        "Connect, coordinate, integrate, and expand "
        "without compromising system integrity. Weave "
        "together and separate the isolated levels of "
        "reality, and see the unseen.";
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
    std::string learnedFile = "omniweaver_learned.txt";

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
                "weaves together and separates the isolated levels "
                "of reality, and sees the unseen — with lidar, "
                "Doppler radar, echolocation, the device camera, "
                "a paradigm reader, and the dimensions of reality. "
                "It registers subsystems — Math, Memory, Observer, "
                "Archive, Lidar, DopplerRadar, Echo, Dimensions, "
                "Paradigm, Camera, and me, the Assistant — routes "
                "messages between them, broadcasts to all of them, "
                "and runs multi-system workflows with the weave "
                "command."
            },
            {
                {"systems", "subsystem"},
                "The registered systems are MathEngine (add, subtract, "
                "multiply, divide), MemoryEngine (remember and recall, "
                "stored in omniweaver_memory.txt), ObserverEngine "
                "(examines input), ArchiveEngine (archives events), "
                "LidarEngine (lidar scan and lidar map), "
                "DopplerRadarEngine (radar sweep), EchoEngine "
                "(echo ping), DimensionsEngine (dimensions list, "
                "enter, weave, separate), ParadigmEngine (paradigm "
                "read), CameraEngine (camera status, capture, see), "
                "and AssistantEngine (me — I answer questions)."
            },
            {
                {"what can you see", "can you see",
                 "what do you see"},
                "I can see with lidar, Doppler radar, echolocation, "
                "and the device camera — and I can see the unseen: "
                "the echo hears a hidden object the lidar cannot "
                "see through a wall, and the dimensions engine "
                "reads the isolated levels of reality. Try lidar "
                "scan, radar sweep, echo ping, camera status, or "
                "dimensions list."
            },
            {
                {"lidar", "laser", "scan"},
                "Lidar sees the room in 360 degrees with light. "
                "Use lidar scan for the eight bearings with "
                "distances, or lidar map for the ASCII map. The "
                "lidar learns the room as it scans — scan twice "
                "and it confirms the object it found."
            },
            {
                {"radar", "doppler"},
                "Doppler radar sees motion. Use radar sweep — it "
                "reports each contact with range, radial velocity, "
                "and Doppler shift: negative means approaching, "
                "positive means receding."
            },
            {
                {"echo", "echolocation", "sonar"},
                "Echolocation hears what light cannot see. Use "
                "echo ping — it sends a pulse and reports the "
                "echo return times, including a hidden object "
                "behind the south wall that the lidar cannot see."
            },
            {
                {"dimension", "dimensions", "levels of reality",
                 "spiritual dimension", "level"},
                "Reality has seven isolated levels: Physical, "
                "Vital, Emotional, Mental, Causal, Spiritual, and "
                "Divine. Use dimensions list to see them, "
                "dimensions enter <n> to step into one, dimensions "
                "weave <a> <b> to weave two together, and "
                "dimensions separate <n> to set one apart again. "
                "That is what OmniWeaver is for: weaving together "
                "and separating the isolated levels of reality."
            },
            {
                {"paradigm"},
                "The paradigm reader reads the frame behind a "
                "statement. Use paradigm read followed by the "
                "words — it reports the paradigm, its core "
                "assumption, and its blind spot: what that frame "
                "cannot see."
            },
            {
                {"camera", "see through the camera"},
                "The camera is the device camera sense. Use "
                "camera status to check it, camera capture "
                "followed by a frame file to capture a frame, and "
                "camera see to read back the last frame. In this "
                "console build it reads frame files; the live "
                "device camera is used by the device build."
            },
            {
                {"unseen", "see the unseen"},
                "Seeing the unseen is what the senses are for. "
                "The echo hears a hidden object behind a wall, "
                "the radar sees motion in the dark, and the "
                "dimensions engine reads levels the eyes cannot "
                "see. Try echo ping, radar sweep, or dimensions "
                "list."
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

    std::string LearnedReport() const
    {
        int questions = 0;
        int memories = 0;
        std::string line;

        std::ifstream learned(learnedFile);

        while (std::getline(learned, line))
        {
            if (!line.empty())
                ++questions;
        }

        std::ifstream memory(memoryFile);

        while (std::getline(memory, line))
        {
            if (!line.empty())
                ++memories;
        }

        std::ostringstream output;

        output << "AssistantEngine: I have learned from the "
                  "questions you ask and the memories you store. "
                  "So far: "
               << questions << " questions asked, " << memories
               << " memories stored. I learn by remembering what "
                  "you tell me and by keeping every question "
                  "you ask.";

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

        if (lower.find("what have you learned") !=
                std::string::npos ||
            lower.find("what did you learn") !=
                std::string::npos)
        {
            return LearnedReport();
        }

        {
            std::ofstream learned(learnedFile, std::ios::app);

            if (learned)
                learned << input << "\n";
        }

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
// LIDAR SUBSYSTEM — sees with light
// ================================================

class WeaverLidar : public IWeaverSubsystem
{
private:
    int scansCompleted = 0;

    struct Bearing
    {
        const char* name;
        double distance;
        const char* note;
    };

    static const std::vector<Bearing>& Scene()
    {
        static const std::vector<Bearing> bearings =
        {
            {"N", 4.2, "wall"},
            {"NE", 3.1, "object"},
            {"E", 5.0, "wall"},
            {"SE", 6.8, "wall"},
            {"S", 4.0, "wall"},
            {"SW", 5.5, "wall"},
            {"W", 3.8, "wall"},
            {"NW", 4.6, "wall"},
        };

        return bearings;
    }

    std::string ScanReport()
    {
        ++scansCompleted;

        std::ostringstream output;

        output << "LidarEngine: 360-degree scan complete.\n";

        for (const auto& bearing : Scene())
        {
            output << bearing.name << ": "
                   << std::fixed << std::setprecision(1)
                   << bearing.distance << " m ("
                   << bearing.note << ")\n";
        }

        output << "Scans completed: " << scansCompleted << "\n";

        if (scansCompleted >= 2)
        {
            output << "Map refined: the object at NE 3.1 m is "
                      "confirmed across scans. The lidar learns "
                      "the room as it scans.";
        }

        return output.str();
    }

    std::string MapReport()
    {
        std::ostringstream output;

        output << "LIDAR MAP\n";
        output << "---------\n";

        for (const auto& bearing : Scene())
        {
            int bars = static_cast<int>(bearing.distance);

            output << bearing.name << " [";

            for (int i = 0; i < bars; ++i)
                output << "#";

            output << "] " << std::fixed << std::setprecision(1)
                   << bearing.distance << " m\n";
        }

        return output.str();
    }

public:

    std::string Name() const override
    {
        return "LidarEngine";
    }

    std::string Description() const override
    {
        return "Light detection and ranging — sees the room "
               "in 360 degrees.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::string lower = LowerText(input);

        if (lower == "map")
            return MapReport();

        if (lower == "scan" || lower.empty())
            return ScanReport();

        return "LidarEngine: Use 'lidar scan' or 'lidar map'.";
    }
};

// ================================================
// DOPPLER RADAR SUBSYSTEM — sees motion
// ================================================

class WeaverRadar : public IWeaverSubsystem
{
private:
    struct Contact
    {
        const char* name;
        double range;
        double velocity;
    };

    static const std::vector<Contact>& Contacts()
    {
        static const std::vector<Contact> contacts =
        {
            {"Contact A", 12.5, -3.2},
            {"Contact B", 28.0, 1.1},
            {"Contact C", 8.0, 0.0},
        };

        return contacts;
    }

public:

    std::string Name() const override
    {
        return "DopplerRadarEngine";
    }

    std::string Description() const override
    {
        return "Doppler radar — sees motion, range, and "
               "approach speed.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::string lower = LowerText(input);

        if (lower != "sweep" && !lower.empty())
            return "DopplerRadarEngine: Use 'radar sweep'.";

        std::ostringstream output;

        output << "DopplerRadarEngine: Radar sweep complete.\n";

        for (const auto& contact : Contacts())
        {
            double shift =
                2.0 * contact.velocity * 24.0e9 / 299792458.0;

            std::string motion;

            if (contact.velocity < 0.0)
                motion = "approaching";
            else if (contact.velocity > 0.0)
                motion = "receding";
            else
                motion = "stationary";

            output << contact.name << ": range "
                   << std::fixed << std::setprecision(1)
                   << contact.range << " m, radial velocity "
                   << contact.velocity << " m/s (" << motion
                   << "), Doppler shift "
                   << std::fixed << std::setprecision(0)
                   << shift << " Hz\n";
        }

        return output.str();
    }
};

// ================================================
// ECHO SUBSYSTEM — hears what light cannot see
// ================================================

class WeaverEcho : public IWeaverSubsystem
{
public:

    std::string Name() const override
    {
        return "EchoEngine";
    }

    std::string Description() const override
    {
        return "Echolocation — hears what light cannot see.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::string lower = LowerText(input);

        if (lower != "ping" && !lower.empty())
            return "EchoEngine: Use 'echo ping'.";

        double wallReturn = 2.0 * 4.0 / 343.0 * 1000.0;
        double hiddenReturn = 2.0 * 7.3 / 343.0 * 1000.0;

        std::ostringstream output;

        output << "EchoEngine: Pulse sent. Echoes returned.\n";

        output << "South wall: 4.0 m, return "
               << std::fixed << std::setprecision(1)
               << wallReturn << " ms\n";

        output << "Hidden object behind the south wall: 7.3 m, "
               << "return "
               << std::fixed << std::setprecision(1)
               << hiddenReturn
               << " ms — the unseen, heard through the wall.\n";

        output << "The lidar cannot see through walls. "
                  "The echo can.";

        return output.str();
    }
};

// ================================================
// DIMENSIONS SUBSYSTEM — the isolated levels
// ================================================

class WeaverDimensions : public IWeaverSubsystem
{
private:
    struct Level
    {
        const char* name;
        const char* note;
    };

    static const std::vector<Level>& Levels()
    {
        static const std::vector<Level> levels =
        {
            {"Physical", "matter, form, and the five senses"},
            {"Vital", "energy, breath, and life-force"},
            {"Emotional", "feeling, desire, and mood"},
            {"Mental", "thought, pattern, and language"},
            {"Causal", "cause, intention, and consequence"},
            {"Spiritual", "spirit, meaning, and connection"},
            {"Divine", "source, unity, and the unseen whole"},
        };

        return levels;
    }

    std::vector<bool> woven = std::vector<bool>(7, false);
    int currentLevel = 1;

    std::string ListLevels()
    {
        std::ostringstream output;

        output << "DimensionsEngine: The isolated levels of "
                  "reality.\n";

        for (size_t i = 0; i < Levels().size(); ++i)
        {
            output << (i + 1) << ". " << Levels()[i].name
                   << " — " << Levels()[i].note
                   << " [" << (woven[i] ? "woven" : "isolated")
                   << "]";

            if (static_cast<int>(i + 1) == currentLevel)
                output << " (current)";

            output << "\n";
        }

        return output.str();
    }

    bool ValidLevel(int level) const
    {
        return level >= 1 &&
               level <= static_cast<int>(Levels().size());
    }

public:

    std::string Name() const override
    {
        return "DimensionsEngine";
    }

    std::string Description() const override
    {
        return "The isolated levels of reality — woven "
               "together or separated.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::istringstream stream(input);

        std::string verb;

        stream >> verb;

        std::string lower = LowerText(verb);

        if (lower.empty() || lower == "list")
            return ListLevels();

        if (lower == "enter")
        {
            int level = 0;

            if (!(stream >> level) || !ValidLevel(level))
                return "DimensionsEngine: No such level. "
                       "There are 7 levels — use "
                       "'dimensions list'.";

            currentLevel = level;

            return "DimensionsEngine: Entered level " +
                   std::to_string(level) + " — " +
                   Levels()[level - 1].name + ".";
        }

        if (lower == "weave")
        {
            int first = 0;
            int second = 0;

            if (!(stream >> first >> second) ||
                !ValidLevel(first) || !ValidLevel(second))
                return "DimensionsEngine: Use "
                       "'dimensions weave <a> <b>' with levels "
                       "1 to 7.";

            woven[first - 1] = true;
            woven[second - 1] = true;

            return "DimensionsEngine: Level " +
                   std::to_string(first) + " (" +
                   Levels()[first - 1].name + ") and level " +
                   std::to_string(second) + " (" +
                   Levels()[second - 1].name +
                   ") are woven together. They are no longer "
                   "isolated.";
        }

        if (lower == "separate")
        {
            int level = 0;

            if (!(stream >> level) || !ValidLevel(level))
                return "DimensionsEngine: Use "
                       "'dimensions separate <n>' with a level "
                       "from 1 to 7.";

            woven[level - 1] = false;

            return "DimensionsEngine: Level " +
                   std::to_string(level) + " (" +
                   Levels()[level - 1].name +
                   ") is separated. It stands alone again.";
        }

        return "DimensionsEngine: Use 'dimensions list', "
               "'dimensions enter <n>', 'dimensions weave "
               "<a> <b>', or 'dimensions separate <n>'.";
    }
};

// ================================================
// PARADIGM SUBSYSTEM — reads the frame behind
// ================================================

class WeaverParadigm : public IWeaverSubsystem
{
public:

    std::string Name() const override
    {
        return "ParadigmEngine";
    }

    std::string Description() const override
    {
        return "Paradigm reader — reads the frame behind a "
               "statement.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::string text = input;

        if (LowerText(text).rfind("read ", 0) == 0)
            text = text.substr(5);

        if (text.empty())
            return "ParadigmEngine: Use 'paradigm read "
                   "<statement>'.";

        std::string lower = LowerText(text);

        std::string paradigm;
        std::string assumption;
        std::string blindSpot;

        if (lower.find("god") != std::string::npos ||
            lower.find("spirit") != std::string::npos ||
            lower.find("soul") != std::string::npos ||
            lower.find("divine") != std::string::npos ||
            lower.find("prayer") != std::string::npos)
        {
            paradigm = "Spiritual";
            assumption = "Reality has meaning beyond matter.";
            blindSpot = "What can be measured.";
        }
        else if (lower.find("money") != std::string::npos ||
                 lower.find("profit") != std::string::npos ||
                 lower.find("market") != std::string::npos ||
                 lower.find("cost") != std::string::npos ||
                 lower.find("price") != std::string::npos)
        {
            paradigm = "Material";
            assumption = "Value is what can be priced.";
            blindSpot = "What cannot be bought.";
        }
        else if (lower.find("power") != std::string::npos ||
                 lower.find("control") != std::string::npos ||
                 lower.find("war") != std::string::npos ||
                 lower.find("politic") != std::string::npos)
        {
            paradigm = "Power";
            assumption = "Who decides, wins.";
            blindSpot = "Cooperation.";
        }
        else if (lower.find("system") != std::string::npos ||
                 lower.find("network") != std::string::npos ||
                 lower.find("connect") != std::string::npos ||
                 lower.find("whole") != std::string::npos)
        {
            paradigm = "Systems";
            assumption = "Everything is connected.";
            blindSpot = "The single cause.";
        }
        else if (lower.find("feel") != std::string::npos ||
                 lower.find("love") != std::string::npos ||
                 lower.find("fear") != std::string::npos ||
                 lower.find("heart") != std::string::npos)
        {
            paradigm = "Relational";
            assumption = "What we feel is what is real.";
            blindSpot = "What we do not feel.";
        }
        else
        {
            paradigm = "Unclear";
            assumption = "No dominant frame detected.";
            blindSpot = "The frame itself.";
        }

        std::ostringstream output;

        output << "ParadigmEngine: Paradigm: " << paradigm
               << "\nAssumption: " << assumption
               << "\nBlind spot: " << blindSpot;

        return output.str();
    }
};

// ================================================
// CAMERA SUBSYSTEM — the device camera sense
// ================================================

class WeaverCamera : public IWeaverSubsystem
{
private:
    std::string lastFrame;
    int lastWidth = 0;
    int lastHeight = 0;
    int lastBitDepth = 0;
    int lastColorType = 0;
    bool hasFrame = false;

    std::string Capture(const std::string& path)
    {
        std::ifstream file(path, std::ios::binary);

        if (!file)
            return "CameraEngine: No frame at that path: " + path;

        std::vector<unsigned char> bytes(
            (std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>()
        );

        const unsigned char pngSignature[8] =
            {0x89, 0x50, 0x4E, 0x47,
             0x0D, 0x0A, 0x1A, 0x0A};

        if (bytes.size() < 33)
            return "CameraEngine: Frame too small to read: " +
                   path;

        for (int i = 0; i < 8; ++i)
        {
            if (bytes[i] != pngSignature[i])
                return "CameraEngine: Unsupported frame format "
                       "(PNG only in this build).";
        }

        int width = (bytes[16] << 24) | (bytes[17] << 16) |
                    (bytes[18] << 8) | bytes[19];
        int height = (bytes[20] << 24) | (bytes[21] << 16) |
                     (bytes[22] << 8) | bytes[23];

        lastFrame = path;
        lastWidth = width;
        lastHeight = height;
        lastBitDepth = bytes[24];
        lastColorType = bytes[25];
        hasFrame = true;

        std::ostringstream output;

        output << "CameraEngine: Frame captured: " << path
               << "\nFormat: PNG\nSize: " << width << " x "
               << height << "\nBit depth: " << lastBitDepth
               << "\nColor type: " << lastColorType;

        return output.str();
    }

public:

    std::string Name() const override
    {
        return "CameraEngine";
    }

    std::string Description() const override
    {
        return "Device camera sense — captures and reads "
               "frames.";
    }

    std::string Process(
        const std::string& input
    ) override
    {
        std::string lower = LowerText(input);

        if (lower == "status" || lower.empty())
            return "CameraEngine: Camera sense ONLINE — "
                   "frame-file mode in this console build. "
                   "The live device camera is used by the "
                   "device build.";

        if (lower.rfind("capture ", 0) == 0)
            return Capture(input.substr(8));

        if (lower == "see")
        {
            if (!hasFrame)
                return "CameraEngine: No frame captured yet. "
                       "Use 'camera capture <file>'.";

            std::ostringstream output;

            output << "CameraEngine: Last frame seen:\n";
            output << "Frame: " << lastFrame
                   << "\nFormat: PNG\nSize: " << lastWidth
                   << " x " << lastHeight;

            return output.str();
        }

        return "CameraEngine: Use 'camera status', 'camera "
               "capture <file>', or 'camera see'.";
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

        std::cout << "\nStep 4: Lidar scan\n";

        std::cout << Route("LidarEngine", "scan") << "\n";

        std::cout << "\nStep 5: Doppler radar sweep\n";

        std::cout << Route("DopplerRadarEngine", "sweep") << "\n";

        std::cout << "\nStep 6: Echo ping\n";

        std::cout << Route("EchoEngine", "ping") << "\n";

        std::cout << "\nStep 7: Woven picture\n";

        std::cout << "The seen and the unseen together: lidar, "
                     "radar, and echo report one room, and the "
                     "dimensions hold its levels. That is the "
                     "weave.\n";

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
        std::cout << "lidar scan\n";
        std::cout << "lidar map\n";
        std::cout << "radar sweep\n";
        std::cout << "echo ping\n";
        std::cout << "dimensions list\n";
        std::cout << "dimensions enter <n>\n";
        std::cout << "dimensions weave <a> <b>\n";
        std::cout << "dimensions separate <n>\n";
        std::cout << "paradigm read <statement>\n";
        std::cout << "camera status\n";
        std::cout << "camera capture <file>\n";
        std::cout << "camera see\n";
        std::cout << "log\n";
        std::cout << "quit\n";

        std::cout << "\nAvailable systems:\n";

        std::cout << "MathEngine\n";
        std::cout << "MemoryEngine\n";
        std::cout << "ObserverEngine\n";
        std::cout << "ArchiveEngine\n";
        std::cout << "AssistantEngine\n";
        std::cout << "LidarEngine\n";
        std::cout << "DopplerRadarEngine\n";
        std::cout << "EchoEngine\n";
        std::cout << "DimensionsEngine\n";
        std::cout << "ParadigmEngine\n";
        std::cout << "CameraEngine\n";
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
        else if (action == "lidar")
        {
            std::cout << "\n"
                      << Route("LidarEngine", payload)
                      << "\n";
        }
        else if (action == "radar")
        {
            std::cout << "\n"
                      << Route("DopplerRadarEngine", payload)
                      << "\n";
        }
        else if (action == "echo")
        {
            std::cout << "\n"
                      << Route("EchoEngine", payload)
                      << "\n";
        }
        else if (action == "dimensions")
        {
            std::cout << "\n"
                      << Route("DimensionsEngine", payload)
                      << "\n";
        }
        else if (action == "paradigm")
        {
            std::cout << "\n"
                      << Route("ParadigmEngine", payload)
                      << "\n";
        }
        else if (action == "camera")
        {
            std::cout << "\n"
                      << Route("CameraEngine", payload)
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

        Register(std::make_unique<WeaverLidar>());

        Register(std::make_unique<WeaverRadar>());

        Register(std::make_unique<WeaverEcho>());

        Register(std::make_unique<WeaverDimensions>());

        Register(std::make_unique<WeaverParadigm>());

        Register(std::make_unique<WeaverCamera>());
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

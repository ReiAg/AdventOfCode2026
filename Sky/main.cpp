#include <ctime>
#include <filesystem>
#include <format>
#include <fstream>
#include <future>
#include <iterator>
#include <print>
#include <string>
#include <vector>
#define NULL __null

class RoboBoy {
  public:
    int Move(char &waypoint) {
        auto wp = CharToWaypoint(waypoint);
        auto delta = wp - currentPos;
        auto extracredit =
            !(wp - currentPos) *
            6; // better than branches, but sucks that needs to be here at all
        auto distance = (MaxWaypointValue + delta) % MaxWaypointValue;
        distance = distance + extracredit;
        distanceTravelled += distance;
        currentPos = wp;
        return distance;
    }

    int Distance() { return distanceTravelled; }

  private:
    enum Waypoints { R = 1, O, Y, G, B, V };
    const int MaxWaypointValue = V;
    inline Waypoints CharToWaypoint(char &c) {
        Waypoints w;
        switch (c) {
        case 'r':
            w = R;
            break;
        case 'o':
            w = O;
            break;
        case 'y':
            w = Y;
            break;
        case 'g':
            w = G;
            break;
        case 'b':
            w = B;
            break;
        case 'v':
            w = V;
            break;
        default:
            throw std::invalid_argument(
                std::format("Invalid path parameter: {}", c));
        }
        return w;
    }
    inline Waypoints CharToWaypoint2(char &c) {
        // i imagine thats what compiler will do under the hood?
        const static int ConversionTable[11] = {
            NULL, Y, B, O, NULL, NULL, R, G, NULL, NULL, V,
        };
        return (Waypoints)ConversionTable[c % 12];
    }
    Waypoints currentPos = R;
    int distanceTravelled = 0;
};

struct ArgumentsForMaRoboBoy {
    ArgumentsForMaRoboBoy(int argc, char **argv) {
        if (argc < 2)
            return;
        std::string argument;
        for (int i = 1; i < argc; i++) {
            argument = std::string(argv[i]);
            if (argument == "-i" || argument == "--input") {
                // ther must be a better way but
                // i am dumb
                if (i + 1 >= argc) {
                    std::println(
                        "at least provide a file or something dude, seek help");
                    ShowHelp = true;
                    break;
                }
                i++;
                InputFilePath = std::string(argv[i]);
            } else if (argument == "-o" || argument == "--optimize") {
                OptimizeInput = true;
            } else {
                ShowHelp = true;
            }
        }
    }
    std::string InputFilePath = "input.txt";
    bool OptimizeInput = false;
    bool ShowHelp = false;
};
const std::string StupidPhrases[] = {
    "All of your bases belong to me!", "I AM A MAD SCIENTIST",
    "All of me belong bases to your!", "i am tired boss"};
const std::string optimizedFilePath = "optimized-input.tmp";
void OptimizeThisShitIntoANewFile(const std::string &filePath) {
    if (std::filesystem::exists(optimizedFilePath)) {
        std::println("Well i hope you didnt need that file, overwriting {}",
                     optimizedFilePath);
    }
    std::ofstream newFile(optimizedFilePath);

    if (!newFile) {
        std::println(stderr, "Achtung! OPTIMIZATION FAILED FILE WOULDNT OPEN I "
                             "REPEAT WE HAVE FAILED... bleh....");
        exit(-1);
    }

    char rankings[] = {'r', 'v', 'b', 'g', 'y', 'o'};
    std::vector<std::future<std::string>> filePaths;
    filePaths.reserve(std::size(rankings));

    for (auto &wp : rankings) {
        filePaths.push_back(
            std::async(std::launch::async, [filePath, wp]() -> std::string {
                std::ifstream inputFile(filePath);
                if (!inputFile) {
                    std::println("couldnt open input file");
                    throw "input file not available";
                }
                const std::string outputFileName =
                    std::format("output_{}.tmp", wp);
                std::ofstream outputFile(outputFileName);
                if (!outputFile) {
                    std::println("failed to open new file {}", outputFileName);
                    throw "failed to open new file";
                }
                char buffer[1024]{};
                for (;;) {
                    inputFile.read(buffer, std::size(buffer) - 1);
                    if (inputFile.gcount() > 0) {
                        buffer[inputFile.gcount()] = 0;
                        std::string str(buffer);
                        std::erase_if(
                            str, [wp](unsigned char c) { return c != wp; });
                        outputFile << str;
                    }
                    if (!inputFile) {
                        break;
                    }
                }
                inputFile.close();
                outputFile.close();
                if (!outputFile) {
                    std::println("failed to write to {}", outputFileName);
                    throw "failed to write to file";
                }

                return outputFileName;
            }));
    }

    std::ofstream finalOptimizedFile(optimizedFilePath);
    if (!finalOptimizedFile) {
        std::println("failed to open file {}", optimizedFilePath);
        throw "fuck you";
    }
    char buffer[1024]{};
    for (auto &fTFN : filePaths) {
        auto filePath = fTFN.get();
        std::ifstream inputFile(filePath);
        for (;;) {
            inputFile.read(buffer, std::size(buffer) - 1);
            if (inputFile.gcount() > 0) {
                buffer[inputFile.gcount()] = 0;
                std::string str(buffer);
                finalOptimizedFile << str;
            }
            if (!inputFile) {
                break;
            }
        }
    }
    finalOptimizedFile.close();
    if (!finalOptimizedFile) {
        throw "fuck you too";
    }
}

int main(int argc, char *argv[]) {
    auto parsedArguments = ArgumentsForMaRoboBoy(argc, argv);
    int thereIsNothingRandomInTheUniverse =
        std::time(nullptr) % (sizeof(StupidPhrases) / sizeof(StupidPhrases[0]));
    if (parsedArguments.ShowHelp) {
        std::println("{}{}",
                     R"(RoboBoy v999.99999.2
        -i, --input:    path to input file
        -o, --optimize: why am i even writing this? who is going to read it? you know i could have vibe coded this shit, but here i sit wasting hours on this stupid comment.... sorry...
        -h, --help:     this help menu

)",
                     StupidPhrases[thereIsNothingRandomInTheUniverse]);
        return 0;
    }

    if (parsedArguments.OptimizeInput) {
        std::println("ONE SECOND, ALFRED IS OPTIMIZING THIS SHIT......");

        OptimizeThisShitIntoANewFile(parsedArguments.InputFilePath);

        std::println("I have finished, Mr. Wayne");
    }

    std::ifstream inputFile(parsedArguments.OptimizeInput
                                ? optimizedFilePath
                                : parsedArguments.InputFilePath);
    if (!inputFile || !inputFile.is_open()) {
        std::println(stderr, "failed to read input file {}",
                     parsedArguments.InputFilePath);
        return -1;
    }

    char buffer[1024]{};
    int steps = 0;
    RoboBoy boyo;
    for (;;) {
        inputFile.read(buffer, sizeof(buffer));
        for (size_t i = 0; i < inputFile.gcount(); i++) {
            if (buffer[i] == '\n')
                continue;
            boyo.Move(buffer[i]);
        }
        if (!inputFile) {
            break;
        }
    }
    if (!inputFile.eof()) {
        std::println(stderr, "error while reading file");
        inputFile.close();
        return -2;
    }
    inputFile.close();
    std::println("Ma boy made {} steps", boyo.Distance());
    if (boyo.Distance() < 64) {
        std::println("DISSAPOINTMENT");
    } else if (boyo.Distance() < 512) {
        std::println("He did all that he could -_-");
    } else {
        std::println("THATS WHY HE IS THE GOAT!!! THE GOAAAAAAAAAAAAAAAAAAAAT");
    }
    return 0;
}

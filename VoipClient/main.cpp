#undef WIN32_LEAN_AND_MEAN
#include "VoipClient.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    // Command Help & Usage
    if (argc == 1) {
        std::cout << "==============================\n";
        std::cout << "      VoIP Client (PJSIP)\n";
        std::cout << "==============================\n";
        std::cout << "Usage:\n\n";
        std::cout << "  Receiver mode (auto-answer):\n";
        std::cout << "     voip-client recv\n\n";
        std::cout << "  Caller mode:\n";
        std::cout << "     voip-client call <extension | sip-uri>\n\n";
        std::cout << "  Examples:\n";
        std::cout << "     voip-client call 2002\n";
        std::cout << "     voip-client call sip:2002@192.168.1.50\n";
        return 0;
    }

    std::string mode = argv[1];
    VoipClient client;


    // RECEIVER MODE (Auto-answer)
    if (mode == "recv")
    {
        if (!client.init(true)) {
            std::cerr << "ERROR: PJSUA Init Failed.\n";
            return 1;
        }

        if (!client.createLocalAccount()) {
            std::cerr << "ERROR: Account Registration Failed.\n";
            return 1;
        }

        std::cout << "Waiting for calls...\n";
        client.loopForever();
    }

    // CALL MODE (Dial Extension or SIP URI)
    if (mode == "call")
    {
        if (argc < 3) {
            std::cerr << "ERROR: Missing extension or SIP URI.\n";
            return 1;
        }

        std::string target = argv[2];

        // Allow dialing "2002" instead of full SIP URI
        if (target.find("sip:") == std::string::npos) {
            // Replace this constant with the FreePBX server IP
            const char* SERVER = "192.168.1.50";
            target = "sip:" + target + "@" + SERVER;
        }

        if (!client.init(false)) {
            std::cerr << "ERROR: PJSUA Init Failed.\n";
            return 1;
        }

        if (!client.createLocalAccount()) {
            std::cerr << "ERROR: Account Registration Failed.\n";
            return 1;
        }

        std::cout << "Dialing: " << target << std::endl;

        if (!client.makeCall(target)) {
            std::cerr << "ERROR: Make Call Failed.\n";
            return 1;
        }

        client.loopForever();
    }

    std::cerr << "ERROR: Invalid argument. Use: recv OR call\n";
    return 0;
}
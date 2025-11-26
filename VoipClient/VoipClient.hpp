#pragma once
#include <pjsua-lib/pjsua.h>
#include <thread>
#include <string>

class VoipClient {
public:
    bool init(bool autoAnswer);
    bool createLocalAccount();
    bool makeCall(const std::string& target);
    void loopForever();

private:
    pjsua_acc_id acc_id;
    bool autoAnswerEnabled = false;

    static void onIncomingCallCallback(pjsua_acc_id acc_id,
        pjsua_call_id call_id,
        pjsip_rx_data* rdata);
    static void onCallStateCallback(pjsua_call_id call_id, pjsip_event* e);
    static void onMediaStateCallback(pjsua_call_id call_id);
};
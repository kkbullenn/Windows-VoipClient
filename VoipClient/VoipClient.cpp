#undef WIN32_LEAN_AND_MEAN
#include "VoipClient.hpp"
#include <iostream>

static VoipClient* g_client = nullptr;


void VoipClient::onIncomingCallCallback(pjsua_acc_id acc_id,
    pjsua_call_id call_id,
    pjsip_rx_data* rdata) {
    (void)acc_id;
    (void)rdata;
    std::cout << "Incoming Call... Auto-answering..." << std::endl;
    pj_str_t reason = pj_str((char*)"OK");
    pjsua_call_answer(call_id, 200, &reason, nullptr);
}


void VoipClient::onCallStateCallback(pjsua_call_id call_id,
    pjsip_event* e) {
    pjsua_call_info ci;
    pjsua_call_get_info(call_id, &ci);
    std::cout << "Call State: " << ci.state_text.ptr << std::endl;
}

void VoipClient::onMediaStateCallback(pjsua_call_id call_id) {
    pjsua_call_info ci;
    pjsua_call_get_info(call_id, &ci);
    if (ci.media_status == PJSUA_CALL_MEDIA_ACTIVE) {
        pjsua_conf_connect(ci.conf_slot, 0);
        pjsua_conf_connect(0, ci.conf_slot);
        std::cout << "Media Active (Audio Connected)" << std::endl;
    }
}


//  Init PJSUA
bool VoipClient::init(bool autoAnswer)
{
    g_client = this;
    autoAnswerEnabled = autoAnswer;

    pjsua_config ua_cfg;
    pjsua_logging_config log_cfg;
    pjsua_media_config media_cfg;

    pjsua_config_default(&ua_cfg);
    pjsua_logging_config_default(&log_cfg);
    pjsua_media_config_default(&media_cfg);

    // Don’t touch media_cfg at all yet
    log_cfg.level = 4;
    log_cfg.console_level = 4;

    // Callbacks
    ua_cfg.cb.on_incoming_call = &VoipClient::onIncomingCallCallback;
    ua_cfg.cb.on_call_state = &VoipClient::onCallStateCallback;
    ua_cfg.cb.on_call_media_state = &VoipClient::onMediaStateCallback;

    pj_status_t status;

    status = pjsua_create();
    if (status != PJ_SUCCESS) {
        std::cerr << "pjsua_create failed: " << status << std::endl;
        return false;
    }

    status = pjsua_init(&ua_cfg, &log_cfg, &media_cfg);
    if (status != PJ_SUCCESS) {
        std::cerr << "pjsua_init failed: " << status << std::endl;
        char err_msg[256];
        pj_strerror(status, err_msg, sizeof(err_msg));
        std::cerr << "Error: " << err_msg << std::endl;
        return false;
    }

    pjsua_transport_config tcfg;
    pjsua_transport_config_default(&tcfg);
    tcfg.port = 5060;

    status = pjsua_transport_create(PJSIP_TRANSPORT_UDP, &tcfg, nullptr);
    if (status != PJ_SUCCESS) {
        std::cerr << "Transport create failed: " << status << std::endl;
        return false;
    }

    status = pjsua_start();
    if (status != PJ_SUCCESS) {
        std::cerr << "pjsua_start failed: " << status << std::endl;
        return false;
    }

    return true;
}

//  Local account
bool VoipClient::createLocalAccount() {
    pjsua_acc_config acc_cfg;
    pjsua_acc_config_default(&acc_cfg);

    // Replace account details with your own here!
    acc_cfg.id = pj_str((char*)"sip:1003@16.52.137.53");
    acc_cfg.reg_uri = pj_str((char*)"sip:16.52.137.53:5060");
    acc_cfg.cred_count = 1;
    acc_cfg.cred_info[0].realm = pj_str((char*)"*");
    acc_cfg.cred_info[0].scheme = pj_str((char*)"digest");
    acc_cfg.cred_info[0].username = pj_str((char*)"1003");
    acc_cfg.cred_info[0].data_type = PJSIP_CRED_DATA_PLAIN_PASSWD;
    acc_cfg.cred_info[0].data = pj_str((char*)"8ebad480a11d4daacb82e3f037a7fd37");

    pj_status_t status = pjsua_acc_add(&acc_cfg, PJ_TRUE, &acc_id);
    return status == PJ_SUCCESS;
}



//  Make Call 
bool VoipClient::makeCall(const std::string& target) {
    pj_str_t uri = pj_str(const_cast<char*>(target.c_str()));
    pj_status_t status = pjsua_call_make_call(acc_id, &uri, 0, nullptr, nullptr, nullptr);
    return status == PJ_SUCCESS;
}


void VoipClient::loopForever() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
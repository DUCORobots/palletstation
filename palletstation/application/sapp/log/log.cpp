#include "log.h"
#include <iostream>
#include "ui_push/UIPush.h"
#include "system/System.h"
#include "sapp/template_trans/StringTemplateTrans.h"

namespace  sapp{



void UISink::sink_it_(const spdlog::details::log_msg &msg)
{
    spdlog::memory_buf_t formatted;
    spdlog::sinks::base_sink<std::mutex>::formatter_->format(msg,formatted);
    std::string tmp = fmt::to_string(formatted);

    if(System::getInstance()->errorLogList.size() > 0) {
        StringTemplateTrans s_t;
        std::vector<std::string> vec = s_t.split(tmp, "]");
        std::string temp = "";
        if(vec.size() > 0) {
            temp = vec.at(vec.size() - 1);
        }
        std::string last_error = System::getInstance()->errorLogList.at(System::getInstance()->errorLogList.size() - 1);
        std::vector<std::string> vec1 = s_t.split(last_error, "]");
        std::string temp1 = "";
        if(vec1.size() > 0) {
            temp1 = vec1.at(vec1.size() - 1);
        }

        if(temp != temp1) { //
            std::lock_guard<std::mutex> lock(System::s_mutex);

            if(System::getInstance()->errorLogList.size() > 5)
                System::getInstance()->errorLogList.erase(System::getInstance()->errorLogList.end());

            System::getInstance()->errorLogList.insert(System::getInstance()->errorLogList.begin(), tmp);
            UIPush::getInstance()->pushLogList(System::getInstance()->errorLogList);
        }
    }
    else {
        System::getInstance()->errorLogList.push_back(tmp);
        UIPush::getInstance()->pushLogList(System::getInstance()->errorLogList);
    }
    //UIPush::getInstance()->pushLog(tmp);
}

void UISink::flush_()
{

}


















}

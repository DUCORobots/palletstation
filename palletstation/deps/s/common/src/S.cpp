#include "s/common/S.h"

#include <memory>


using namespace s;
using namespace s::common;


namespace {

    s::common::Log::Ptr _log;

    S::Ptr* _newInstance = nullptr;

    S::Ptr sinstance() {
        static S::Ptr _sinstance = std::make_shared<S>();
        if (_newInstance != NULL) {
            _sinstance = *_newInstance;
            delete _newInstance;
            _newInstance = NULL;
        }
        return _sinstance;
    }
}

S::S(void):
    _initialized(false),
    _name("s")
{


}

S::~S(void)
{
}

void S::finalize()
{
}

void S::initialize()
{
    _initialized = true;

}

bool S::isInitialized() const {
	return _initialized;
}

void S::init(int argc, const char* const * argv)
{
    const S::Ptr instance = sinstance();
    instance->initialize();
}

void S::init(const std::string &name)
{
    const S::Ptr instance = sinstance();
    instance->_name = name;
    instance->initialize();
}

void S::setLog(s::common::Log::Ptr log){
	_log = log;
}

s::common::Log& S::getLog()
{
    return *_log;
}

s::common::Log::Ptr S::getLogPtr()
{
	return _log;
}

void S::finish() {
    sinstance()->finalize();
}

S::Ptr S::getInstance(){
    S::Ptr instance = sinstance();
	if (!instance->isInitialized())
		instance->initialize();
	return instance;
}

void S::setInstance(S::Ptr s){
    _newInstance = new Ptr(s);
}

std::string S::getName() const
{
    return _name;
}

void S::logOut(unsigned int slm_handle)
{

}

void S::logIn()
{

}

bool S::verifyModuleLicense(int id)
{

}


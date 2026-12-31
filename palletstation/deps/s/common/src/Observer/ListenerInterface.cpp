#include "s/common/Observer/ListenerInterface.h"
#include "s/common/Observer/Observer.h"
using namespace std;

namespace  s{
namespace common {


void ListenerInterface::attach(std::shared_ptr<Observer> observer)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    _observers_list.push_back(observer);
}

void ListenerInterface::remove(const std::string &name)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    for(auto it=_observers_list.begin();it!=_observers_list.end();++it)
    {
        if((*it)->getName()==name)
        {
            _observers_list.erase(it);
            return ;
        }
    }
}

void ListenerInterface::notify(std::shared_ptr<void> self, std::shared_ptr<s::common::PropertyMap> params)
{
    std::lock_guard<std::recursive_mutex> lock(_mu);
    std::list<std::shared_ptr<Observer> >::iterator iter = _observers_list.begin();
    for(; iter != _observers_list.end(); iter++)
        (*iter)->update(self,params);
}

void ListenerCollector::registerListener(const string &obj_id, std::shared_ptr<ListenerInterface> listener)
{
    std::lock_guard<std::recursive_mutex > lock(_mu);
    _listener_map[obj_id]=listener;

}

std::shared_ptr<ListenerInterface> ListenerCollector::getListener(const string &obj_id)
{
    std::lock_guard<std::recursive_mutex > lock(_mu);
    return _listener_map[obj_id].lock();

}

void ListenerCollector::changeObjUUID(const string &uuid, const string &new_uuid)
{
    std::lock_guard<std::recursive_mutex > lock(_mu);
    auto it=_listener_map.find(uuid);
    if(it!=_listener_map.end())
    {
        std::weak_ptr<ListenerInterface> copy=it->second;
        _listener_map.erase(it);
        _listener_map[new_uuid]=copy;
    }

}

void ListenerCollector::resourceRecycle()
{
    //std::cout<<_listener_map.size()<<std::endl;
    std::lock_guard<std::recursive_mutex > lock(_mu);
    std::map<std::string ,std::weak_ptr<ListenerInterface> >::iterator it;
    for(it=_listener_map.begin();it!=_listener_map.end();)
    {
       if(!getListener(it->first))
       {
           it=_listener_map.erase(it);
       }else {
           ++it;
       }
    }
    //std::cout<<"handle after:"<<_listener_map.size()<<std::endl;
}

std::map<std::string ,std::weak_ptr<ListenerInterface> >ListenerCollector::_listener_map;
std::recursive_mutex ListenerCollector::_mu;





































}
}

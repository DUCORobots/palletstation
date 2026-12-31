#ifndef S_COMMON_LISTENER_INTERFACE_H
#define S_COMMON_LISTENER_INTERFACE_H
#include <memory>
#include <s/common/Core/PropertyMap.h>
#include <list>

namespace  s{
namespace common {

class Observer;


class ListenerInterface
{
public:
  virtual ~ListenerInterface() {};
  void attach(std::shared_ptr<Observer> observer);

  void remove(const std::string &name);

  void notify(std::shared_ptr<void> self,std::shared_ptr<s::common::PropertyMap> params);

private:
  std::list<std::shared_ptr<Observer>  > _observers_list; //观察者链表
  std::recursive_mutex _mu;
};

class ListenerCollector
{
public:
    static void registerListener(const std::string & obj_id,std::shared_ptr<ListenerInterface> listener);
    static std::shared_ptr<ListenerInterface> getListener(const std::string & obj_id);
    static void changeObjUUID(const std::string& uuid,const std::string& new_uuid);
    static void resourceRecycle();


private:
    static std::map<std::string ,std::weak_ptr<ListenerInterface> > _listener_map;
    static std::recursive_mutex _mu;

};




















}
}
#endif

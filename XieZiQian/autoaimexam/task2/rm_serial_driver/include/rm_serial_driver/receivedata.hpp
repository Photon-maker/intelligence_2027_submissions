#ifndef RM_SERIAL_DRIVER__RECEIVEDATA_HPP_
#define RM_SERIAL_DRIVER__RECEIVEDATA_HPP_

#include <memory>
#include <utility>
#include <vector>

#include "rm_serial_driver/handler_base.hpp"
#include "rm_serial_driver/rm_serial_driver.hpp"

/*
packet.hpp每增加一个字段，在receive目录下写一个.hpp，#include一下，
然后在在文件末尾加 REGISTER_HANDLER；减少一个字段，把include注释掉，
*/

// 处理函数放在/receive，一个字段一个文件
#include "rm_serial_driver/receive/bullet_speed.hpp"
#include "rm_serial_driver/receive/detect_color.hpp"
#include "rm_serial_driver/receive/gimbal_state.hpp"
#include "rm_serial_driver/receive/play_state.hpp"
#include "rm_serial_driver/receive/task_mode.hpp"
#include "rm_serial_driver/receive/tracker_command.hpp"

namespace rm_serial_driver
{

// 队列：持有各个 handler 对象，资源随 handler 一起创建、一起销毁
class DataHandlerQueue
{
public:
  // 注册一个 handler：handler 自己创建并持有自己的资源
  void add(std::unique_ptr<HandlerBase> handler)
  {
    handlers_.push_back(std::move(handler));
  }

  void run(const ReceivePacket & packet)
  {
    for (auto & handler : handlers_) {
      handler->handle(packet);
    }
  }

private:
  std::vector<std::unique_ptr<HandlerBase>> handlers_;
};

//防止receivedata.hpp被多个编译单元include时重复定义
inline DataHandlerQueue & getDataQueue()
{
  static DataHandlerQueue queue;
  return queue;
}

//注册处理队列
inline void RMSerialDriver::init_queue()
{
  for (auto & factory : handlerRegistry()) {
    getDataQueue().add(factory(this));
  }
}

}  // namespace rm_serial_driver

#endif  // RM_SERIAL_DRIVER__RECEIVEDATA_HPP_

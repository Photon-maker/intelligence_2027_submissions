#ifndef RM_SERIAL_DRIVER__HANDLER_BASE_HPP_
#define RM_SERIAL_DRIVER__HANDLER_BASE_HPP_

#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include <rclcpp/rclcpp.hpp>

#include "rm_serial_driver/packet.hpp"

namespace rm_serial_driver
{
// 所有处理器的统一接口，下面各个 handler 都继承它
class HandlerBase
{
public:
  virtual ~HandlerBase() = default;
  virtual void handle(const ReceivePacket & packet) = 0;
};

using HandlerFactory = std::function<std::unique_ptr<HandlerBase>(rclcpp::Node *)>;

// 函数内静态，保证全程序只有一份，且初始化顺序安全
inline std::vector<HandlerFactory> & handlerRegistry()
{
  static std::vector<HandlerFactory> registry;
  return registry;
}

// 静态对象的构造函数负责把自己塞进注册表
class HandlerRegistrar
{
public:
  explicit HandlerRegistrar(HandlerFactory factory)
  {
    handlerRegistry().push_back(std::move(factory));
  }
};

//放在每个handler头文件末尾完成注册
#define REGISTER_HANDLER(HandlerType)                                          \
  namespace {                                                                  \
  const ::rm_serial_driver::HandlerRegistrar kRegister_##HandlerType(          \
    [](rclcpp::Node * node) -> std::unique_ptr<::rm_serial_driver::HandlerBase> { \
      return std::make_unique<HandlerType>(node);                              \
    });                                                                        \
  }

}  // namespace rm_serial_driver

#endif  // RM_SERIAL_DRIVER__HANDLER_BASE_HPP_

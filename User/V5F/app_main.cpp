#include "app_main.h"

#include "FreeRTOS.h"
#include "task.h"

#include "ch32_gpio.hpp"
#include "ch32_timebase.hpp"
#include "ch32_usb_dev.hpp"
#include "cdc_uart.hpp"
#include "desc_dev.hpp"
#include "desc_str.hpp"

namespace
{

constexpr auto kUsbStringEn = LibXR::USB::DescriptorStrings::MakeLanguagePack(
    LibXR::USB::DescriptorStrings::Language::EN_US, "KeruTech",
    "CH32H417 USBFS CDC Echo", "CDC-");

class UsbCdcEchoApp
{
 public:
  UsbCdcEchoApp()
      : cdc_(256, 256, 8, LibXR::USB::Endpoint::EPNumber::EP1,
             LibXR::USB::Endpoint::EPNumber::EP2,
             LibXR::USB::Endpoint::EPNumber::EP3),
        device_({LibXR::CH32USBOtgFS::EPConfig(
                     LibXR::RawData(ep0_buffer_, sizeof(ep0_buffer_))),
                 LibXR::CH32USBOtgFS::EPConfig(
                     LibXR::RawData(data_in_buffer_, sizeof(data_in_buffer_)), true),
                 LibXR::CH32USBOtgFS::EPConfig(
                     LibXR::RawData(data_out_buffer_, sizeof(data_out_buffer_)), false),
                 LibXR::CH32USBOtgFS::EPConfig(
                     LibXR::RawData(comm_in_buffer_, sizeof(comm_in_buffer_)), true)},
                LibXR::USB::DeviceDescriptor::PacketSize0::SIZE_64, 0xCAFE, 0x4170,
                0x0100, {&kUsbStringEn}, {{&cdc_}}),
        read_callback_(LibXR::Callback<LibXR::ErrorCode>::Create(
            [](bool in_isr, UsbCdcEchoApp* self, LibXR::ErrorCode status)
            { self->OnReadReady(in_isr, status); },
            this)),
        write_callback_(LibXR::Callback<LibXR::ErrorCode>::Create(
            [](bool in_isr, UsbCdcEchoApp* self, LibXR::ErrorCode status)
            { self->OnWriteDone(in_isr, status); },
            this)),
        read_operation_(read_callback_),
        write_operation_(write_callback_)
  {
  }

  void Start()
  {
    device_.Init(false);
    device_.Start(false);
    ArmRead(false);
  }

 private:
  void ArmRead(bool in_isr)
  {
    auto ans = cdc_.Read({nullptr, 0}, read_operation_, in_isr);
    ASSERT(ans == LibXR::ErrorCode::OK);
  }

  void OnReadReady(bool in_isr, LibXR::ErrorCode status)
  {
    if (status != LibXR::ErrorCode::OK)
    {
      return;
    }

    const size_t readable = cdc_.read_port_->Size();
    const size_t chunk = readable < sizeof(echo_buffer_) ? readable : sizeof(echo_buffer_);
    if (chunk == 0)
    {
      ArmRead(in_isr);
      return;
    }

    static LibXR::ReadOperation read_now;
    auto ans = cdc_.Read({echo_buffer_, chunk}, read_now, in_isr);
    ASSERT(ans == LibXR::ErrorCode::OK);

    ans = cdc_.Write({echo_buffer_, chunk}, write_operation_, in_isr);
    ASSERT(ans == LibXR::ErrorCode::OK);
  }

  void OnWriteDone(bool in_isr, LibXR::ErrorCode status)
  {
    if (status == LibXR::ErrorCode::OK)
    {
      ArmRead(in_isr);
    }
  }

 private:
  alignas(4) uint8_t ep0_buffer_[64] = {};
  alignas(4) uint8_t data_in_buffer_[64] = {};
  alignas(4) uint8_t data_out_buffer_[64] = {};
  alignas(4) uint8_t comm_in_buffer_[16] = {};
  uint8_t echo_buffer_[64] = {};

  LibXR::USB::CDCUart cdc_;
  LibXR::CH32USBOtgFS device_;
  LibXR::Callback<LibXR::ErrorCode> read_callback_;
  LibXR::Callback<LibXR::ErrorCode> write_callback_;
  LibXR::ReadOperation read_operation_;
  LibXR::WriteOperation write_operation_;
};

UsbCdcEchoApp usb_cdc_echo;

}  // namespace

extern "C" void app_main(void)
{
  LibXR::CH32Timebase timebase;
  LibXR::CH32GPIO led(GPIOE, GPIO_Pin_3);
  usb_cdc_echo.Start();

  while (true)
  {
    led.Write(true);
    vTaskDelay(pdMS_TO_TICKS(700));
    led.Write(false);
    vTaskDelay(pdMS_TO_TICKS(700));
  }
}

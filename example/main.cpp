#include <IOKit/hid/IOHIDElement.h>
#include <IOKit/hid/IOHIDUsageTables.h>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <pqrs/osx/autorelease_pool.hpp>
#include <pqrs/osx/iokit_hid_device.hpp>
#include <pqrs/osx/iokit_hid_manager.hpp>
#include <pqrs/osx/iokit_service_monitor.hpp>
#include <pthread.h>
#include <utility>

int main() {
  // Worker threads inherit this mask. Handle SIGINT on the main thread so
  // shutdown can safely wait for callbacks and release the manager.
  sigset_t signals;
  sigemptyset(&signals);
  sigaddset(&signals, SIGINT);
  if (const auto error = pthread_sigmask(SIG_BLOCK, &signals, nullptr); error != 0) {
    std::cerr << "pthread_sigmask failed: " << std::strerror(error) << std::endl;
    return EXIT_FAILURE;
  }

  auto time_source = std::make_shared<pqrs::dispatcher::hardware_time_source>();
  auto dispatcher = std::make_shared<pqrs::dispatcher::dispatcher>(time_source,
                                                                   pqrs::osx::autorelease_pool::execute_with_autorelease_pool);
  pqrs::osx::iokit_service_monitor::initialize_shared_run_loop_thread(
      pqrs::cf::run_loop_thread::failure_policy::abort);

  std::vector<pqrs::cf::cf_ptr<CFDictionaryRef>> matching_dictionaries{
      pqrs::osx::iokit_hid_manager::make_matching_dictionary(
          pqrs::hid::usage_page::generic_desktop,
          pqrs::hid::usage::generic_desktop::keyboard),

      pqrs::osx::iokit_hid_manager::make_matching_dictionary(
          pqrs::hid::usage_page::generic_desktop,
          pqrs::hid::usage::generic_desktop::mouse),

      pqrs::osx::iokit_hid_manager::make_matching_dictionary(
          pqrs::hid::usage_page::generic_desktop,
          pqrs::hid::usage::generic_desktop::pointer),
  };

  pqrs::osx::iokit_hid_manager::handlers callbacks{
      .device_matched = [](auto&& registry_entry_id, auto&& device_ptr) {
        if (device_ptr) {
          auto hid_device = pqrs::osx::iokit_hid_device(*device_ptr);
          std::cout << "device_matched registry_entry_id:" << registry_entry_id << std::endl;
          if (hid_device.conforms_to(pqrs::hid::usage_page::generic_desktop,
                                     pqrs::hid::usage::generic_desktop::keyboard)) {
            std::cout << "  conforms_to keyboard" << std::endl;
          }
          if (auto manufacturer = hid_device.find_manufacturer()) {
            std::cout << "  manufacturer:" << *manufacturer << std::endl;
          }
          if (auto product = hid_device.find_product()) {
            std::cout << "  product:" << *product << std::endl;
          }
          if (auto serial_number = hid_device.find_serial_number()) {
            std::cout << "  serial_number:" << *serial_number << std::endl;
          }
          if (auto vendor_id = hid_device.find_vendor_id()) {
            std::cout << "  vendor_id:" << *vendor_id << std::endl;
          }
          if (auto product_id = hid_device.find_product_id()) {
            std::cout << "  product_id:" << *product_id << std::endl;
          }
          if (auto location_id = hid_device.find_location_id()) {
            std::cout << "  location_id:" << *location_id << std::endl;
          }
          if (auto country_code = hid_device.find_country_code()) {
            std::cout << "  country_code:" << *country_code << std::endl;
          }
          if (auto device_address = hid_device.find_device_address()) {
            std::cout << "  device_address:" << *device_address << std::endl;
          }

#if 0
          std::cout << "  ";
          for (const auto& e : hid_device.make_elements()) {
            std::cout << IOHIDElementGetUsagePage(*e) << "," << IOHIDElementGetUsage(*e)
                      << " (" << IOHIDElementGetLogicalMin(*e) << " - " << IOHIDElementGetLogicalMax(*e) << "), ";
          }
          std::cout << std::endl;
#endif
        }
      },
      .device_terminated = [](auto&& registry_entry_id) {
        std::cout << "device_terminated registry_entry_id:" << registry_entry_id << std::endl;
      },
      .error_occurred = [](auto&& message, auto&& kern_return) {
        std::cerr << "error_occurred " << message << " " << kern_return << std::endl;
      },
  };

  auto hid_manager = pqrs::osx::iokit_hid_manager::make(dispatcher,
                                                        matching_dictionaries,
                                                        std::move(callbacks));
  if (!hid_manager) {
    std::cerr << "Failed to create the HID manager." << std::endl;
    dispatcher->terminate();
    pqrs::osx::iokit_service_monitor::terminate_shared_run_loop_thread();
    return 1;
  }

  // ============================================================

  int received_signal = 0;
  const auto wait_error = sigwait(&signals, &received_signal);
  if (wait_error != 0) {
    std::cerr << "sigwait failed: " << std::strerror(wait_error) << std::endl;
  }

  // ============================================================

  hid_manager = nullptr;

  dispatcher->terminate();
  dispatcher = nullptr;
  pqrs::osx::iokit_service_monitor::terminate_shared_run_loop_thread();

  std::cout << "finished" << std::endl;

  return wait_error == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

[![Build Status](https://github.com/pqrs-org/cpp-osx-iokit_hid_device/workflows/CI/badge.svg)](https://github.com/pqrs-org/cpp-osx-iokit_hid_device/actions)
[![License](https://img.shields.io/badge/license-Boost%20Software%20License-blue.svg)](https://github.com/pqrs-org/cpp-osx-iokit_hid_device/blob/main/LICENSE.md)

# cpp-osx-iokit_hid_device

A wrapper of `IOHIDDevice`.

## Requirements

cpp-osx-iokit_hid_device depends the following classes.

- [pqrs::cf::array](https://github.com/pqrs-org/cpp-cf-array)
- [pqrs::cf::cf_ptr](https://github.com/pqrs-org/cpp-cf-cf_ptr)
- [pqrs::cf::string](https://github.com/pqrs-org/cpp-cf-string)
- [pqrs::hid](https://github.com/pqrs-org/cpp-hid)
- [pqrs::osx::iokit_registry_entry](https://github.com/pqrs-org/cpp-osx-iokit_registry_entry)
- [pqrs::osx::iokit_types](https://github.com/pqrs-org/cpp-osx-iokit_types)

## Install

Copy `include/pqrs` and `vendor/vendor/include` directories into your include directory.

## Refreshing vendored dependencies

Run the following command from the repository root.

```shell
make -C vendor update
```

/*
 * The payment contract the static-plugin example's application resolves by name.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/PaymentProvider.hpp"

namespace com::example::plugin {

PaymentProvider::PaymentProvider() : DefaultObject() {
}

PaymentProvider::~PaymentProvider() = default;
} // namespace com::example::plugin

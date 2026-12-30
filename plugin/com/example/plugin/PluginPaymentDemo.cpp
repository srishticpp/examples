// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Plugin: host an application that extends itself with static plugins.
//
// The application core below knows only the `PaymentProvider` interface and the
// names of two workflow steps. Both implementations live inside plugins that
// register themselves through their `PluginContext`; the core never names a
// plugin class, and it runs unchanged when a plugin is not installed.
#include "com/example/plugin/EventPrinter.hpp"
#include "com/example/plugin/InventoryPlugin.hpp"
#include "com/example/plugin/PaymentProvider.hpp"
#include "com/example/plugin/StripePaymentPlugin.hpp"

#include "com/srishticpp/config/Config.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/plugin/PluginManager.hpp"
#include "com/srishticpp/plugin/PluginState.hpp"
#include "com/srishticpp/workflow/Workflow.hpp"
#include "com/srishticpp/workflow/WorkflowContext.hpp"
#include "com/srishticpp/workflow/WorkflowResult.hpp"

using namespace com::srishticpp::config;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using com::srishticpp::plugin::PluginManager;
using com::srishticpp::plugin::PluginState;
using com::srishticpp::plugin::PluginVersion;
using namespace com::srishticpp::workflow;

namespace com::example::plugin {

/**
 * The application core: it names an interface and two step names, nothing more.
 *
 * PaymentProvider is the stable contract; InventoryPlugin and StripePaymentPlugin
 * supply everything else through their PluginContext.
 */
class PluginPaymentDemo {
public:
   static void main(sunused const Array<String>& args) {
      // The host publishes who it is; plugins can read it, but nothing else.
      PluginManager manager = PluginManager::create("checkout"_s,
                                                    PluginVersion(2_si, 1_si, 0_si));

      // Per-plugin configuration: each plugin sees only its own section.
      JsonObject stripeSection;
      JsonObject plugins;
      JsonObject root;

      stripeSection.put("apiKey"_s, "sk_test_example"_s);
      plugins.put("stripe-payment"_s, stripeSection);
      root.put("plugins"_s, plugins);
      manager.setConfiguration(Config(root));

      manager.addEventListener(SafePointer<EventPrinter>::create());

      // Registration order is deliberately the wrong way round: the host resolves
      // the dependency order itself.
      manager.getRegistry()
      .add(SafePointer<StripePaymentPlugin>::create())
      .add(SafePointer<InventoryPlugin>::create());

      System::out.formatln("Starting {} plugin(s)..."_s, manager.getRegistry().size());
      manager.startAll();
      reportPlugins(manager);

      // The application resolves the interface it knows; the implementation came
      // from a plugin it never named.
      SafePointer<PaymentProvider> payments =
         manager.services().get<PaymentProvider>("stripe"_s);

      System::out.println("Direct service call: "_s + payments->charge("A-1"_s));

      // The steps both plugins contributed compose into one workflow.
      Array<String> stepNames = Array<String>::of("reserve-stock"_s, "charge-card"_s);

      Workflow        checkout = manager.buildWorkflow("checkout"_s, stepNames);
      WorkflowContext context  = WorkflowContext::create("checkout"_s);

      context.putString("orderId"_s, "A-1"_s);

      const WorkflowResult result = checkout.execute(context);

      System::out.println("Workflow: "_s + WorkflowStatus::name(result.getStatus()));
      System::out.println("  reservationId: "_s
                          + context.getString("reservationId"_s, String::EMPTY));
      System::out.println("  chargeId:      "_s
                          + context.getString("chargeId"_s, String::EMPTY));

      // A plugin is not unloaded while the application still holds something it
      // contributed, so let go of the service and the workflow first.
      payments = SafePointer<PaymentProvider>(null);
      checkout = Workflow(null);

      // Shutdown runs in reverse dependency order and withdraws every contribution.
      manager.unloadAll();
      System::out.formatln(
         "After unloadAll: services={}, steps={}"_s,
         manager.services().size(), manager.getWorkflowStepNames().length());
      reportPlugins(manager);
   }

private:
   /// Prints one line per registered plugin and its state.
   static void reportPlugins(const PluginManager& manager) {
      const Array<String> ids = manager.getPluginIds();

      for (sint i = 0_si; i < ids.length(); ++i) {
         System::out.formatln("  {} -> {}"_s, ids[i], PluginState::name(manager.getState(ids[i])));
      }
   }
};
} // namespace com::example::plugin

SRISHTI_MAIN(com::example::plugin::PluginPaymentDemo)

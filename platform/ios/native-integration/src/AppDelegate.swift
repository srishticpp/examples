// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

import UIKit

@main
final class AppDelegate: UIResponder, UIApplicationDelegate {
    func application(_ application: UIApplication,
                     didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]?) -> Bool {
        // Process-wide Srishti setup, once, before any scene asks for work.
        SRSTextTools.installConsoleLogging()
        return true
    }
}

// @objc(SceneDelegate) gives the class the unqualified Objective-C name that
// Info.plist.in's UISceneDelegateClassName names. A Swift class's default
// runtime name carries its module ("SrishtiNativeIntegration.SceneDelegate").
@objc(SceneDelegate)
final class SceneDelegate: UIResponder, UIWindowSceneDelegate {
    var window: UIWindow?
    private let results = SRSResultsView(title: "Srishti Swift",
                                         subtitle: "Swift calling Srishti through Objective-C++")

    func scene(_ scene: UIScene, willConnectTo session: UISceneSession,
               options connectionOptions: UIScene.ConnectionOptions) {
        guard let windowScene = scene as? UIWindowScene else { return }
        let controller = UIViewController()
        controller.view = results
        let window = UIWindow(windowScene: windowScene)
        window.rootViewController = controller
        window.makeKeyAndVisible()
        self.window = window

        // 1. Text both ways, including an emoji outside the BMP.
        show("section", "Text across the bridge", "")
        show("ok", "describe(\"  Grüße aus Pune 👋  \")", SRSTextTools.describe("  Grüße aus Pune 👋  "))

        // 2. A Srishti exception arriving as a Swift error.
        show("section", "Errors", "")
        do {
            _ = try SRSTextTools.parseQuantity("twelve")
            show("fail", "parseQuantity(\"twelve\")", "returned instead of throwing")
        } catch {
            show("ok", "parseQuantity(\"twelve\") threw", error.localizedDescription)
        }
        if let quantity = try? SRSTextTools.parseQuantity("12") {
            show("ok", "parseQuantity(\"12\")", "\(quantity)")
        }

        // 3. The crash handler Srishti installs when the app starts.
        show("section", "Process", "")
        show("row", "Srishti crash handler", SRSTextTools.crashHandlerEnabled() ? "installed" : "disabled")
        show("row", "System::out", "routed to the unified log")

        // 4. Callbacks from a Srishti thread, delivered on the main queue.
        show("section", "Callbacks from a Srishti thread", "")
        SRSTextTools.countDown(from: 3, onTick: { [weak self] remaining, message in
            self?.show("row", "Tick \(remaining)", message)
        }, completion: { [weak self] in
            self?.show("ok", "Countdown", "finished on the Srishti thread")
        })
    }

    private func show(_ kind: String, _ label: String, _ value: String) {
        NSLog("%@ %@", label, value)
        results.appendRow("\(kind)\t\(label)\t\(value)")
    }
}

import SwiftUI
import UIKit

@MainActor
private enum HomeScreenQuickAction {
    static let startRecordingType = "com.iamwilliamli.LiveTranscriber.startRecording"
    static let startRecordingURL = URL(string: "livetranscriber://record?start=1")!
}

@MainActor
final class HomeScreenQuickActionRouter {
    static let shared = HomeScreenQuickActionRouter()
    static let didRequestRoute = Notification.Name("HomeScreenQuickActionRouter.didRequestRoute")

    private var pendingURL: URL?

    private init() {}

    func route(_ shortcutItem: UIApplicationShortcutItem) -> Bool {
        guard shortcutItem.type == HomeScreenQuickAction.startRecordingType else {
            return false
        }

        pendingURL = HomeScreenQuickAction.startRecordingURL
        NotificationCenter.default.post(name: Self.didRequestRoute, object: nil)
        return true
    }

    func consumePendingURL() -> URL? {
        let url = pendingURL
        pendingURL = nil
        return url
    }
}

/// Tracks whether the app may submit GPU (Metal) work.
///
/// iOS rejects Metal command buffers from apps that are in the background, so
/// local models (Whisper) must fall back to the CPU while the app is backgrounded,
/// for example while recording with the screen locked. The flag is read from
/// background queues, so it is guarded by a lock instead of the main actor.
final class AppGPUAvailability: @unchecked Sendable {
    static let shared = AppGPUAvailability()

    private let lock = NSLock()
    private var isInForeground = true
    private var observers: [NSObjectProtocol] = []

    private init() {}

    var allowsGPUWork: Bool {
        lock.lock()
        defer { lock.unlock() }
        return isInForeground
    }

    @MainActor
    func startObserving(application: UIApplication) {
        guard observers.isEmpty else {
            return
        }

        setInForeground(application.applicationState != .background)

        let center = NotificationCenter.default
        observers = [
            center.addObserver(
                forName: UIApplication.didEnterBackgroundNotification,
                object: nil,
                queue: nil
            ) { [weak self] _ in
                self?.setInForeground(false)
            },
            center.addObserver(
                forName: UIApplication.willEnterForegroundNotification,
                object: nil,
                queue: nil
            ) { [weak self] _ in
                self?.setInForeground(true)
            }
        ]
    }

    private func setInForeground(_ value: Bool) {
        lock.lock()
        isInForeground = value
        lock.unlock()
    }
}

final class LiveTranscriberAppDelegate: NSObject, UIApplicationDelegate {
    func application(
        _ application: UIApplication,
        didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]? = nil
    ) -> Bool {
        AppGPUAvailability.shared.startObserving(application: application)
        application.shortcutItems = []
        return true
    }

    func application(
        _ application: UIApplication,
        configurationForConnecting connectingSceneSession: UISceneSession,
        options: UIScene.ConnectionOptions
    ) -> UISceneConfiguration {
        if let shortcutItem = options.shortcutItem {
            Task { @MainActor in
                _ = HomeScreenQuickActionRouter.shared.route(shortcutItem)
            }
        }

        return UISceneConfiguration(
            name: nil,
            sessionRole: connectingSceneSession.role
        )
    }

    func application(
        _ application: UIApplication,
        performActionFor shortcutItem: UIApplicationShortcutItem,
        completionHandler: @escaping (Bool) -> Void
    ) {
        Task { @MainActor in
            completionHandler(HomeScreenQuickActionRouter.shared.route(shortcutItem))
        }
    }
}

@main
struct LiveTranscriberApp: App {
    @UIApplicationDelegateAdaptor(LiveTranscriberAppDelegate.self) private var appDelegate

    init() {
        AppTypography.configureUIKitAppearances()
    }

    var body: some Scene {
        WindowGroup {
            ContentView()
        }
    }
}

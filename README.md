# SrishtiCpp examples

Small example programs for [SrishtiCpp](https://srishticpp.com), a C++20 application framework with Java-inspired
APIs. SrishtiCpp compiles to native code, with no virtual machine, and targets macOS, Windows, Linux, Android and iOS.

```cpp
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;

class Hello {
public:
   static void main(sunused const Array<String>& args) {
      const JsonElement parsed = Json::parse(R"({"name":"Ada","year":1815})"_s);

      System::out.println("Hello, "_s + parsed.asObject().getString("name"_s));
   }
};

SRISHTI_MAIN(Hello)
```

**[Website](https://srishticpp.com)** ·
**[Documentation](https://docs.srishticpp.com)** ·
**[Download the SDK](https://srishticpp.com/download)** ·
**[Your first application](https://docs.srishticpp.com/latest/guide_first_application.html)**

## The examples

There is one directory for each module of the framework. Its README lists the programs in it and says which ones need a
network connection, an account or a device.

New here? Read [Hello](lang/com/example/lang/basics/HelloDemo.cpp),
[lists](collection/com/example/collection/lists/ArrayListDemo.cpp),
[JSON](json/com/example/json/ParseDemo.cpp),
[SQL with SQLite](sdbc/com/example/sdbc/PreparedStatementDemo.cpp),
[a web server](httpserver/com/example/httpserver/basic/HelloDemo.cpp) and
[a desktop window](ui/com/example/ui/windows/HelloWindowDemo.cpp), in that order.

### Core

| Module | What it covers | Start here |
|---|---|---|
| [`lang`](lang/) | Core types, strings, memory handles, reflection and processes | [HelloDemo](lang/com/example/lang/basics/HelloDemo.cpp) |
| [`collection`](collection/) | Lists, sets, maps and collection algorithms | [ArrayListDemo](collection/com/example/collection/lists/ArrayListDemo.cpp) |
| [`concurrent`](concurrent/) | Threads, executors, futures and synchronization | [ThreadDemo](concurrent/com/example/concurrent/threads/ThreadDemo.cpp) |
| [`io`](io/) | Files, streams and compression | [FileReadWriteDemo](io/com/example/io/files/FileReadWriteDemo.cpp) |
| [`nio`](nio/) | File and socket channels | [FileChannelDemo](nio/com/example/nio/FileChannelDemo.cpp) |
| [`time`](time/) | Dates, times, durations, time zones and formatting | [InstantDemo](time/com/example/time/InstantDemo.cpp) |
| [`util`](util/) | Properties, resource bundles and general-purpose utilities | [Base64Demo](util/com/example/util/Base64Demo.cpp) |
| [`math`](math/) | Portable mathematics, numerical algorithms and geometry | [ArrayMathDemo](math/com/example/math/ArrayMathDemo.cpp) |
| [`unicode`](unicode/) | Unicode text processing, locales and internationalization | [BreakIteratorDemo](unicode/com/example/unicode/BreakIteratorDemo.cpp) |
| [`validate`](validate/) | Stateless value and syntax validation | [IdentityValidationDemo](validate/com/example/validate/identity/IdentityValidationDemo.cpp) |

### Data and documents

| Module | What it covers | Start here |
|---|---|---|
| [`json`](json/) | JSON parsing, writing and object mapping | [ParseDemo](json/com/example/json/ParseDemo.cpp) |
| [`xml`](xml/) | XML parsing, writing and document models | [ParseDemo](xml/com/example/xml/ParseDemo.cpp) |
| [`csv`](csv/) | Streaming CSV parsing and printing | [StreamingDemo](csv/com/example/csv/StreamingDemo.cpp) |
| [`templates`](templates/) | Server-side templates with context-aware escaping | [TemplatesEmailRenderingDemo](templates/com/example/templates/TemplatesEmailRenderingDemo.cpp) |
| [`pdf`](pdf/) | PDF documents, pages, fonts, rendering and text extraction | [CommentsDemo](pdf/com/example/pdf/CommentsDemo.cpp) |
| [`sdbc`](sdbc/) | Database access, SQLite, transactions and ORM | [ConnectionDemo](sdbc/com/example/sdbc/ConnectionDemo.cpp) |
| [`postgres`](postgres/) | PostgreSQL database driver for SDBC | [QuickStartDemo](postgres/com/example/postgres/QuickStartDemo.cpp) |
| [`storage`](storage/) | Provider-neutral binary object storage | [BasicDemo](storage/com/example/storage/BasicDemo.cpp) |
| [`cache`](cache/) | Temporary object caching in the JCache style | [BasicCacheDemo](cache/com/example/cache/BasicCacheDemo.cpp) |

### Networking and web

| Module | What it covers | Start here |
|---|---|---|
| [`net`](net/) | Sockets, TLS and network addresses | [UriUrlDemo](net/com/example/net/UriUrlDemo.cpp) |
| [`httpclient`](httpclient/) | HTTP client requests, responses and connections | [GetDemo](httpclient/com/example/httpclient/requests/GetDemo.cpp) |
| [`httpserver`](httpserver/) | HTTP server, routing, controllers, filters and views | [HelloDemo](httpserver/com/example/httpserver/basic/HelloDemo.cpp) |
| [`httpgateway`](httpgateway/) | Reverse proxy, routing and load balancing for HTTP | [HelloDemo](httpgateway/com/example/httpgateway/basic/HelloDemo.cpp) |
| [`web`](web/) | Request, response and handler contracts for applications | [HelloWebDemo](web/com/example/web/HelloWebDemo.cpp) |
| [`wsclient`](wsclient/) | WebSocket client connections and sessions | [ConnectDemo](wsclient/com/example/wsclient/ConnectDemo.cpp) |
| [`oauth`](oauth/) | OAuth 2.0 and OpenID Connect sign-in and tokens | [OAuthDemo](oauth/com/example/oauth/OAuthDemo.cpp) |

### Desktop and mobile UI

| Module | What it covers | Start here |
|---|---|---|
| [`ui`](ui/) | Windows, controls, graphics, layout and printing | [HelloWindowDemo](ui/com/example/ui/windows/HelloWindowDemo.cpp) |
| [`uimarkup`](uimarkup/) | Declarative UI markup registry and attribute binding | [MarkupRegistryDemo](uimarkup/com/example/uimarkup/registry/MarkupRegistryDemo.cpp) |
| [`textcheck`](textcheck/) | Spelling, grammar and suggestions from the system checker | [CheckingDemo](textcheck/com/example/textcheck/CheckingDemo.cpp) |
| [`speech`](speech/) | Text to speech and speech recognition | [SpeakDemo](speech/com/example/speech/SpeakDemo.cpp) |

### Images, audio and compute

| Module | What it covers | Start here |
|---|---|---|
| [`image`](image/) | Immutable images, pixel formats, codecs and transformations | [ImageDemo](image/com/example/image/ImageDemo.cpp) |
| [`audio`](audio/) | Audio formats, codecs, capture, processing and playback | [ProbeDemo](audio/com/example/audio/capabilities/ProbeDemo.cpp) |
| [`video`](video/) | Video containers, frames, processing and playback | [VideoCapabilitiesDemo](video/com/example/video/capabilities/VideoCapabilitiesDemo.cpp) |
| [`compute`](compute/) | Typed vectors, matrices, tensors and portable computation | [MatrixDemo](compute/com/example/compute/MatrixDemo.cpp) |

### Devices

| Module | What it covers | Start here |
|---|---|---|
| [`biometric`](biometric/) | Fingerprint, face and device PIN verification | [BiometricDemo](biometric/com/example/biometric/BiometricDemo.cpp) |
| [`bluetooth`](bluetooth/) | Bluetooth Low Energy scanning, connections and GATT | [BluetoothDemo](bluetooth/com/example/bluetooth/BluetoothDemo.cpp) |
| [`serial`](serial/) | Serial ports read and written through streams | [SerialDemo](serial/com/example/serial/SerialDemo.cpp) |
| [`sensors`](sensors/) | Motion, light and location sensors | [SensorsDemo](sensors/com/example/sensors/SensorsDemo.cpp) |

### Security and identity

| Module | What it covers | Start here |
|---|---|---|
| [`crypto`](crypto/) | Cryptographic keys, signatures, hashes and ciphers | [MessageDigestDemo](crypto/com/example/crypto/digest/MessageDigestDemo.cpp) |
| [`auth`](auth/) | Authentication and authorization contracts | [AuthorizationDemo](auth/com/example/auth/authorization/AuthorizationDemo.cpp) |
| [`jwt`](jwt/) | JSON Web Token signing, verification and claims | [Hs256IssueVerifyDemo](jwt/com/example/jwt/signing/Hs256IssueVerifyDemo.cpp) |
| [`ldapclient`](ldapclient/) | LDAPv3 directory searches, binds and updates | [DirectoryQueryDemo](ldapclient/com/example/ldapclient/DirectoryQueryDemo.cpp) |

### Mail and remote access

| Module | What it covers | Start here |
|---|---|---|
| [`mail`](mail/) | Email messages, addresses, MIME and templated mail | [EmailMessageDemo](mail/com/example/mail/EmailMessageDemo.cpp) |
| [`smtpclient`](smtpclient/) | SMTP client for sending email | [LoopbackDemo](smtpclient/com/example/smtpclient/quickstart/LoopbackDemo.cpp) |
| [`imapclient`](imapclient/) | IMAP client for reading and managing mailboxes | [ReadOnlyAgentDemo](imapclient/com/example/imapclient/ReadOnlyAgentDemo.cpp) |
| [`sshclient`](sshclient/) | SSH client sessions, authentication and remote commands | [SshPasswordCommandDemo](sshclient/com/example/sshclient/commands/SshPasswordCommandDemo.cpp) |
| [`sftpclient`](sftpclient/) | SFTP client for remote files over SSH | [QuickStartDemo](sftpclient/com/example/sftpclient/connection/QuickStartDemo.cpp) |

### Application services

| Module | What it covers | Start here |
|---|---|---|
| [`context`](context/) | Application context, dependency injection and bean lifecycles | [BeanLifecycleDemo](context/com/example/context/BeanLifecycleDemo.cpp) |
| [`config`](config/) | Application configuration and layered settings | [EnvPlaceholderDemo](config/com/example/config/EnvPlaceholderDemo.cpp) |
| [`log`](log/) | Loggers, handlers, formatters and configuration | [ConsoleDemo](log/com/example/log/ConsoleDemo.cpp) |
| [`event`](event/) | Typed in-process application events | [PublishSubscribeDemo](event/com/example/event/PublishSubscribeDemo.cpp) |
| [`messaging`](messaging/) | Broker-neutral typed messaging between processes | [MessageModelDemo](messaging/com/example/messaging/MessageModelDemo.cpp) |
| [`observability`](observability/) | Metrics, tracing, health and exporters | [HealthDemo](observability/com/example/observability/HealthDemo.cpp) |
| [`resilience`](resilience/) | Circuit breakers, retries, rate limits and bulkheads | [RetryDemo](resilience/com/example/resilience/RetryDemo.cpp) |
| [`workflow`](workflow/) | Workflow steps, context, retries and compensation | [WorkflowCheckoutDemo](workflow/com/example/workflow/WorkflowCheckoutDemo.cpp) |
| [`plugin`](plugin/) | Plugin hosting, lifecycle and service registry | [PluginPaymentDemo](plugin/com/example/plugin/PluginPaymentDemo.cpp) |

### AI tools

| Module | What it covers | Start here |
|---|---|---|
| [`mcpclient`](mcpclient/) | MCP client for tools, resources and prompts | [ClientHandlersDemo](mcpclient/com/example/mcpclient/ClientHandlersDemo.cpp) |
| [`mcpserver`](mcpserver/) | MCP server for tools, resources, prompts and tasks | [ToolServerDemo](mcpserver/com/example/mcpserver/tools/ToolServerDemo.cpp) |

### Testing

| Module | What it covers | Start here |
|---|---|---|
| [`testing`](testing/) | Assertions, fixtures, registration and test execution | [BasicTestingExample](testing/com/example/testing/BasicTestingExample.cpp) |
| [`testingcli`](testingcli/) | Test entry point, filtering and command-line execution | [CliTestingExample](testingcli/com/example/testingcli/CliTestingExample.cpp) |
| [`testinghttp`](testinghttp/) | In-process and live HTTP application testing | [HttpTestingExample](testinghttp/com/example/testinghttp/HttpTestingExample.cpp) |
| [`testingjson`](testingjson/) | Structural JSON and JSON-path assertions | [JsonTestingExample](testingjson/com/example/testingjson/JsonTestingExample.cpp) |
| [`testingreport`](testingreport/) | Console, JUnit XML and JSON test reports | [ReportingExample](testingreport/com/example/testingreport/ReportingExample.cpp) |
| [`testingui`](testingui/) | Headless UI tests that drive real controls | [UiRobotDemo](testingui/com/example/testingui/robot/UiRobotDemo.cpp) |

### Android and iOS apps

The [Android](platform/android/) and [iOS](platform/ios/) directories hold small apps built with Gradle and Xcode. Each
has its own README with the setup it needs.

## Build and run

You need the SrishtiCpp SDK, which is a separate download and is not in this repository, a C++20 compiler, and CMake
3.28 or newer. [Install the SDK](https://docs.srishticpp.com/latest/guide_installation.html) first; it needs a free
SrishtiCpp account. The SDK is not offered in every country yet:
[check yours](https://srishticpp.com/country-availability).

Set `SRISHTI_SDK` to the `root` that `srishti sdk info` prints, then build one example from this directory. Its target
name is in its module's README.

macOS and Linux:

```sh
export SRISHTI_SDK="<root>"
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target JsonParseDemo
./build/json/JsonParseDemo
```

Windows, in a Visual Studio developer PowerShell:

```powershell
$env:SRISHTI_SDK = (srishti sdk info --json | ConvertFrom-Json).root
cmake -S . -B build
cmake --build build --config Release --target JsonParseDemo
.\build\json\Release\JsonParseDemo.exe
```

Leave out `--target` to build them all, which takes a while.

An example that is a single source file also builds without CMake, with the SDK's own compiler command:

```sh
srishtic json/com/example/json/ParseDemo.cpp -o JsonParseDemo
./JsonParseDemo
```

The examples here match the current SDK release. If yours is older, use the `examples` directory that was installed with
it.

## AI assistants

[AGENTS.md](AGENTS.md) tells an assistant how to use this repository, and [index.json](index.json) lists every module.
For the documentation, point it at [llms.txt](https://docs.srishticpp.com/latest/llms.txt), which lists every guide. The SDK also
includes an MCP server that looks up the framework's API:
[set it up](https://docs.srishticpp.com/latest/guide_ai_integration.html).

## Help

[Contact us](https://srishticpp.com/contact) with a question or a problem.

## License

The examples in this repository are under the [MIT License](LICENSE), so you may copy them into your own applications.
The SrishtiCpp SDK is a separate product with its own license agreement, which you accept in your account before you
download it; see [pricing and licensing](https://srishticpp.com/pricing). The MIT License here does not apply to the
SDK or to the SrishtiCpp name and logo.

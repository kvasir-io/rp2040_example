// rp2040_example: toggles a LED and says so on the UART. The strings and the pin are what blink.test.yaml waits for in
// the Wokwi simulator.
#include "ApplicationConfig.hpp"
//

#include <kvasir/StartUp/StartUp.hpp>
#include <kvasir/Util/Periodic.hpp>
#include <span>
#include <string_view>

namespace {
constexpr std::string_view ledOn  = "LED on\n";
constexpr std::string_view ledOff = "LED off\n";

// The DMA reads `s` in place: only for strings that live as long as the program, like the two above.
void print(std::string_view s) {
    if(Uart::transferInProgress()) {
        UC_LOG_W("UART busy, line dropped");
        return;
    }
    Uart::sendNocopy(std::as_bytes(std::span{s.data(), s.size()}));
}
}   // namespace

int main() {
    Kvasir::Every<Clock> blink{std::chrono::milliseconds{250}};
    bool                 on = false;

    while(true) {
        if(blink.due()) {
            on = !on;
            if(on) {
                apply(set(HW::Pin::led{}));
            } else {
                apply(clear(HW::Pin::led{}));
            }
            print(on ? ledOn : ledOff);
            UC_LOG_D("Led: {}", on);
        }
        Startup::run<Kvasir::Hook::MainLoop>();   // the stack protector and the boot guard
    }
}

template struct Kvasir::Startup::Start<Startup>;

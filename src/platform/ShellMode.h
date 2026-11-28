#pragma once

namespace orbit::ShellMode {

// "Console mode": start Orbit automatically when the user logs in to Windows.
bool isAutostartEnabled();
bool setAutostart(bool enabled);

}  // namespace orbit::ShellMode

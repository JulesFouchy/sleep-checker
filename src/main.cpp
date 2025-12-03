#include <windows.h>
//
#include <chrono>
#include <ctime>
#include <shellapi.h>
#include <thread>

#if defined(NDEBUG)
#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
#endif

void SendNotification() {
  NOTIFYICONDATA nid = {};
  nid.cbSize = sizeof(NOTIFYICONDATA);
  nid.hWnd = nullptr;
  nid.uFlags = NIF_INFO;
  nid.dwInfoFlags = NIIF_INFO;

  // Notification title and message
  lstrcpy(nid.szInfoTitle, TEXT("AU DODO"));
  lstrcpy(nid.szInfo, TEXT("Go lire un livre, et dormir dans 1 heure"));

  Shell_NotifyIcon(NIM_ADD, &nid);
  Shell_NotifyIcon(NIM_DELETE, &nid);
}

int main() {
  while (true) {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm;
    localtime_s(&local_tm, &now_c);

    if (local_tm.tm_hour >= 23 || local_tm.tm_hour < 8)
      SendNotification();

    std::this_thread::sleep_for(std::chrono::minutes(1)); // Check every minute
  }
}

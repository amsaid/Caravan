// HostPath finds Korean loose assets whose directory entries retain the
// client's original CP949 bytes instead of UTF-8.
#include <cstdio>
#include <cstdlib>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

#include "TestMain.h"
#include "Win32Internal.h"

namespace port::win32 {

UINT AnsiCodePage() {
  return 949;
}

std::string AnsiToUtf8(std::string_view text) {
  std::string result;
  for (std::size_t index = 0; index < text.size();) {
    if (text.substr(index, 2) == "\xB0\xA1") {
      result += "\xEA\xB0\x80";
      index += 2;
    } else {
      result += text[index++];
    }
  }
  return result;
}

std::string Utf8ToAnsi(std::string_view text) {
  std::string result;
  for (std::size_t index = 0; index < text.size();) {
    if (text.substr(index, 3) == "\xEA\xB0\x80") {
      result += "\xB0\xA1";
      index += 3;
    } else {
      result += text[index++];
    }
  }
  return result;
}

}  // namespace port::win32

int main() {
  char temporary[] = "/tmp/port_host_path_test_XXXXXX";
  char* root = mkdtemp(temporary);
  PORT_CHECK(root != nullptr);
  if (root == nullptr) {
    return port::test::Finish();
  }

  constexpr char kCp949Directory[] = "\xB0\xA1";
  const std::string looseDirectory = std::string(root) + "/" + kCp949Directory;
  PORT_CHECK(mkdir(looseDirectory.c_str(), 0700) == 0);

  const std::string request = std::string(root) + "\\\xB0\xA1\\sprite.bmp";
  const std::string resolved = port::win32::HostPath(request.c_str());
  PORT_CHECK(resolved == looseDirectory + "/sprite.bmp");

  PORT_CHECK(rmdir(looseDirectory.c_str()) == 0);
  PORT_CHECK(rmdir(root) == 0);
  return port::test::Finish();
}

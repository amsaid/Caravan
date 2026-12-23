#include <fcntl.h>
#include <string>
#include <unistd.h>

#include "TestMain.h"
#include "Win32Internal.h"

int main() {
  constexpr char kUtf8Korean[] = "\xEA\xB0\x80";
  constexpr char kCp949Korean[] = "\xB0\xA1";
  PORT_CHECK(port::win32::FilesystemNameToAnsi(kUtf8Korean) == kCp949Korean);
  PORT_CHECK(port::win32::FilesystemNameToAnsi(kCp949Korean) == kCp949Korean);
  PORT_CHECK(port::win32::FilesystemNameToAnsi("sprite.bmp") == "sprite.bmp");

  char temporary[] = "/tmp/port_filename_encoding_test_XXXXXX";
  char* root = mkdtemp(temporary);
  PORT_CHECK(root != nullptr);
  if (root == nullptr) {
    return port::test::Finish();
  }

  const std::string name = std::string("item_") + kCp949Korean + ".bmp";
  const std::string path = std::string(root) + "/" + name;
  const int fd = open(path.c_str(), O_CREAT | O_WRONLY, 0600);
  PORT_CHECK(fd >= 0);
  if (fd >= 0) {
    close(fd);
  }

  const std::string pattern = std::string(root) + "/*";
  WIN32_FIND_DATAA found{};
  HANDLE search = FindFirstFileA(pattern.c_str(), &found);
  PORT_CHECK(search != INVALID_HANDLE_VALUE);
  if (search != INVALID_HANDLE_VALUE) {
    bool foundName = false;
    do {
      foundName |= std::string(found.cFileName) == name;
    } while (FindNextFileA(search, &found));
    PORT_CHECK(foundName);
    FindClose(search);
  }

  PORT_CHECK(unlink(path.c_str()) == 0);
  PORT_CHECK(rmdir(root) == 0);
  return port::test::Finish();
}

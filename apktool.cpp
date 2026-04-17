#include <windows.h>
#include <stdio.h>

int main() {
  char path[MAX_PATH];
  GetModuleFileName(NULL, path, MAX_PATH);
  char *ext = strstr(path, ".exe");
  if (!ext) {
    return 1;
  }
  memcpy(ext, ".jar", 4);
  char cmd[MAX_PATH] = "java -jar ";
  strcat(cmd, path);
  const char *q = GetCommandLineA();
  const char *p = strchr(q, ' ');
  if (p) {
    strcat(cmd, p);
  }
  STARTUPINFOA si = { sizeof(STARTUPINFOA) };
  PROCESS_INFORMATION pi = { 0 };
  if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
      return 1;
  }
  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD exitCode;
  GetExitCodeProcess(pi.hProcess, &exitCode);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  return exitCode;
}
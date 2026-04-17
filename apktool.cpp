#include <windows.h>
#include <stdio.h>

int main() {
  const char *q = GetCommandLineA();
  const char *p = strchr(q, ' ');
  const char *c = "java -jar apktool.jar ";
  if (p) {
    while(*p == ' ') ++p;
    char *s = (char *) malloc (strlen(c) + strlen(p) + 1);
    strcpy(s, c);
    strcat(s, p);
    q = s;
  } else {
    q = c;
  }

  STARTUPINFOA si = { sizeof(STARTUPINFOA) };
  PROCESS_INFORMATION pi = { 0 };
  if (!CreateProcessA(NULL, (LPSTR) q, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
      printf("CreateProcess failed (%lu).\n", GetLastError());
      return 1;
  }
  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD exitCode;
  GetExitCodeProcess(pi.hProcess, &exitCode);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  return exitCode;
}
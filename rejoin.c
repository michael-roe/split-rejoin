#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wchar.h>

static wchar_t buff[1024];

int main(int argc, char **argv)
{
int len;
int blank_lines;

  setlocale(LC_ALL, getenv("LANG"));

  blank_lines = 0;
  while (fgetws(buff, sizeof(buff), stdin) != 0)
  {
    len = wcslen(buff);
    if (buff[len - 1] == '\n')
    {
      buff[len - 1] = '\0';
      len--;
    }

    if (wcsncmp(buff, L"-----F", 6) == 0)
    {
    }
    else if (len == 0)
    {
      blank_lines++;
    }
    else
    {
      if (blank_lines == 0)
      {
        wprintf(L" %ls", buff);
        blank_lines = 0;
      }
      else 
      {
        wprintf(L"\n\n%ls", buff);
        blank_lines = 0;
      }
    }
  }

  return 0;
}



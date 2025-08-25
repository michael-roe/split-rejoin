#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wchar.h>

static wchar_t buff[1024];

int main(int argc, char **argv)
{
int len;
int col;
int select;
int blank_lines;
wchar_t *cp;
wchar_t *cp2;

  setlocale(LC_ALL, getenv("LANG"));

  if (argc < 2)
  {
    fwprintf(stderr, L"Usage: split <column>\n");
    exit(-1);
  }
  select = strtol(argv[1], NULL, 10);
  fwprintf(stderr, L"Extracting column %d\n", select);

  while (fgetws(buff, sizeof(buff), stdin) != 0)
  {
    len = wcslen(buff);
    if (buff[len - 1] == '\n')
    {
      buff[len - 1] = '\0';
      len--;
    }

    if (wcsncmp(buff, L"----File", 8) == 0)
    {
      wprintf(L"page break\n");
    }

    if (wcsstr(buff, L"--") != NULL)
    {
      col = 0;
      cp = buff;
      while (cp)
      {
        cp2 = wcsstr(cp, L"--");
        if (cp2)
        {
          *cp2 = '\0';
          if (col == select)
          {
            wprintf(L"%ls\n", cp);
          }
          cp = cp2 + 2; 
          col++;
        }
        else
        {
          if (col == select)
          {
            wprintf(L"%ls\n", cp);
          }
          cp = NULL;
        }
      }
    }
  }

  return 0;
}



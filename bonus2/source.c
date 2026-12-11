#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int language = 0;

void greetuser(const char *fullname)
{
    char greeting[76];

    if (language == 1) {
        strcpy(greeting, "Hyvää päivää ");
    }
    else if (language == 2) {
        strcpy(greeting, "Goedemiddag! ");
    }
    else {
        strcpy(greeting, "Hello ");
    }

    strcat(greeting, fullname);
    puts(greeting);
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        return 1;
    }

    char fullname[0x4c];
    memset(fullname, 0, sizeof(fullname));

    char *firstname = fullname;
    char *lastname  = fullname + 0x28;

    strncpy(firstname, argv[1], 0x28);
    strncpy(lastname,  argv[2], 0x20);

    char *lang_env = getenv("LANG");
    if (lang_env != NULL) {
        if (memcmp(lang_env, "fi", 2) == 0) {
            language = 1;
        }
        else if (memcmp(lang_env, "nl", 2) == 0) {
            language = 2;
        }
    }

    greetuser(fullname);

    return 0;
}

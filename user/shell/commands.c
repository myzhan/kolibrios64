/* Native command table for programs/system/shell/modules/module_command.c.
 * Keep help order and the hidden /sys/@notify spelling stable. All entries
 * take a writable tail so dispatch never calls through a mismatched type. */
static void shell_cp(char *args) { shell_transfer(FILE_COPY_REPLACE, args); }
static void shell_mv(char *args) { shell_transfer(FILE_MOVE_REPLACE, args); }

const Builtin commands[] = {
    {"help", shell_help,
        "help [COMMAND]\n"
        "List built-ins or show help for one command.\n"},
    {"ver", shell_ver,
        "ver [cpu | kernel]\n"
        "Display the Shell name, CPU vendor or kernel executable ABI.\n"},
    {"about", shell_about,
        "about\n"
        "Display information about Shell.\n"},
    {"kfetch", shell_kfetch,
        "kfetch\n"
        "Display the KolibriOS logo and system information.\n"},
    {"shutdown", shell_shutdown,
        "shutdown\n"
        "Power off the computer through ACPI.\n"},
    {"reboot", shell_reboot,
        "reboot\n"
        "Restart the computer through ACPI.\n"},
    {"pwd", shell_pwd,
        "pwd\n"
        "Print the current working directory.\n"},
    {"cd", shell_cd,
        "cd DIRECTORY\n"
        "Change the working directory.\n"},
    {"ls", shell_list,
        "ls [-1] [DIRECTORY]\n"
        "List directory contents. Use -1 for a single column.\n"},
    {"lsmod", shell_lsmod,
        "lsmod\n"
        "List active native drivers, their classes and instance counts.\n"},
    {"cat", shell_cat,
        "cat FILE\n"
        "Print a file to the terminal.\n"},
    {"readlink", shell_readlink,
        "readlink PATH\n"
        "Print the stored symbolic link target.\n"},
    {"ln", shell_ln,
        "ln [-s] TARGET LINK\n"
        "Create a hard link, or a symbolic link with -s.\n"},
    {"more", shell_cat,
        "more FILE\n"
        "Print a file. Use Page Up and Page Down to scroll.\n"},
    {"echo", shell_echo,
        "echo TEXT [> FILE | >> FILE]\n"
        "Print text, replace a file or append to a file.\n"},
    {"alias", shell_alias,
        "alias [NAME=COMMAND]\n"
        "List or define command shortcuts for this session.\n"},
    {"mkdir", shell_mkdir,
        "mkdir DIRECTORY\n"
        "Create a directory and any missing parents.\n"},
    {"rm", shell_rm,
        "rm [-r] PATH\n"
        "Remove an entry. Use -r to remove a directory tree.\n"},
    {"cp", shell_cp,
        "cp SOURCE DESTINATION\n"
        "Copy a file or directory.\n"
        "Keep the source name inside an existing directory.\n"},
    {"mv", shell_mv,
        "mv SOURCE DESTINATION\n"
        "Move or rename a file or directory.\n"
        "Keep the source name inside an existing directory.\n"},
    {"touch", shell_touch,
        "touch FILE\n"
        "Create an empty file or update its timestamps.\n"},
    {"ren", shell_ren,
        "ren PATH NAME\n"
        "Rename an entry in its current directory.\n"},
    {"rmdir", shell_rmdir,
        "rmdir DIRECTORY\n"
        "Remove an empty directory.\n"},
    {"run", shell_run,
        "run [-b|-c] PATH [ARGUMENTS]\n"
        "Run a program, #SHS or #! tcc -run script. Use -b for background or -c to share this console.\n"
        "Compile in this console: tcc -o hello.bin hello.c\n"},
    {"clear", shell_clear,
        "clear\n"
        "Clear the terminal and its scrollback.\n"},
    {"exit", shell_exit_command,
        "exit [0..255]\n"
        "Exit Shell with an optional status code.\n"},
    {"history", shell_history,
        "history\n"
        "List recent commands. Up and Down recall them.\n"},
    {"date", shell_date,
        "date\n"
        "Display the RTC date and time.\n"},
    {"uptime", shell_uptime,
        "uptime\n"
        "Display time elapsed since the system started.\n"},
    {"free", shell_free,
        "free [-v]\n"
        "Display total, free and used physical memory.\n"
        "  -v  Include pages, faults, kernel heap and task switches.\n"},
    {"ps", shell_proc_ps,
        "ps [NAME]\n"
        "List processes or remember the PID of the matching process.\n"},
    {"sleep", shell_proc_sleep,
        "sleep HUNDREDTHS\n"
        "Pause Shell for the given number of hundredths of a second.\n"},
    {"kill", shell_proc_kill,
        "kill PID | kill all\n"
        "Request that processes exit.\n"},
    {"pkill", shell_proc_pkill,
        "pkill NAME\n"
        "Request that every process with the given name exit.\n"},
    {"waitfor", shell_proc_waitfor,
        "waitfor [PID]\n"
        "Wait for the given process or the last remembered PID.\n"},
    {"@notify", shell_notify,
        "@notify PARAMETER\n"
        "Show a desktop notification.\n"},
    {notify_path, shell_notify, "@notify PARAMETER\nShow a desktop notification.\n"},
    {0, 0, 0}
};

const unsigned shell_visible_count = sizeof(commands)/sizeof(commands[0]) - 2;

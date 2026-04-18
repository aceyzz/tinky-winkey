#include "tinky.h"

static const t_command_entry g_commands[] = {
	{"install", install_service},
	{"start", start_service},
	{"stop", stop_service},
	{"delete", delete_service},
	{NULL, NULL}
};

static BOOL dispatch_command(const char *command)
{
	for (int i = 0; g_commands[i].cmd; i++) {
		if (strcmp(command, g_commands[i].cmd) == 0)
			return g_commands[i].handler();
	}
	return FALSE;
}

static int help_usage(void)
{
	printf("Usage: .\\svc.exe [command]\n");
	printf("Commands:\n");
	for (int i = 0; g_commands[i].cmd; i++)
		printf("  %s\n", g_commands[i].cmd);
	return 0;
}

int main(int argc, char **argv)
{
	SERVICE_TABLE_ENTRYA dispatch_table[] = {
		{SERVICE_NAME, (LPSERVICE_MAIN_FUNCTIONA)service_main},
		{NULL, NULL}
	};

	if (argc != 2)
		return help_usage();

	if (argc == 1) {
		if (!StartServiceCtrlDispatcherA(dispatch_table))
			return help_usage();
		return 0;
	}

	if (!dispatch_command(argv[1])) {
		printf("Unknown command: %s\n", argv[1]);
		return help_usage();
	}

	return 0;
}

#include <stdio.h>
#include <sys/utsname.h>
#include <stdint.h>

// Add get_system_uptime() here
double get_system_uptime(void)
{
	FILE *file = fopen("/proc/uptime", "r");

	if (file == NULL)
{
	perror("fopen");
	return -1.0;
}
double uptime;

if (fscanf(file, "%lf", &uptime) != 1)
{
	fclose(file);
	return -1.0;
}
	fclose(file);
	return uptime;

}
int main(void)
{
    struct utsname system_info;

    if (uname(&system_info) == -1)
    {
        perror("uname");
        return 1;
    }

    printf("==================================\n");
    printf("       LINUX BOOT INSPECTOR\n");
    printf("==================================\n");

    printf("System:       %s\n", system_info.sysname);
    printf("Hostname:     %s\n", system_info.nodename);
    printf("Kernel:       %s\n", system_info.release);
    printf("Architecture: %s\n", system_info.machine);

    printf("==================================\n");

double uptime = get_system_uptime();

if (uptime >= 0)
{
    uint64_t total_seconds = (uint64_t)uptime;

    uint64_t seconds = total_seconds % 60;

    uint64_t total_minutes = total_seconds / 60;
    uint64_t minutes = total_minutes % 60;

    uint64_t total_hours = total_minutes / 60;
    uint64_t hours = total_hours % 24;

    uint64_t days = total_hours / 24;

    printf("Uptime: %lu days, %lu hours, %lu minutes, %lu seconds\n",
       (unsigned long)days,
       (unsigned long)hours,
       (unsigned long)minutes,
       (unsigned long)seconds);



}

else
{
	printf("Uptime:		unavailable\n");

}
    return 0;
}


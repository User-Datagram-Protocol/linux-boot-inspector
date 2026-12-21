#include <stdio.h>
#include <sys/utsname.h>
#include <stdint.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>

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

void get_memory_info(void)
{
	FILE *file = fopen("/proc/meminfo", "r");
	
		if (file == NULL)
	{
		perror("fopen");
		return;
	}

	char line[256];

	unsigned long total_memory = 0;
	unsigned long available_memory = 0;
	
	while (fgets(line, sizeof(line), file) != NULL)
{
		
	if (strncmp(line, "MemTotal:", 9) == 0)
{

	if (sscanf(line, "MemTotal: %lu kB", &total_memory) != 1)
{
    fprintf(stderr, "Failed to parse MemTotal\n");
}

}
	if (strncmp(line, "MemAvailable:", 13) == 0)
{
	
	if (sscanf(line, "MemAvailable: %lu kB", &available_memory) != 1)
{
    fprintf(stderr, "Failed to parse MemAvailable\n");
}

}
}
	fclose(file);
	printf("Total Memory:	%.2f MB\n", total_memory / 1024.0);
	printf("Available Memory:	%.2f  MB\n", total_memory / 1024.0);
}

void get_cpu_info(void)
{

	FILE *file = fopen("/proc/cpuinfo", "r");
	if (file == NULL)

	{
		perror("fopen");
		return;

	
	}

char line[256];

char cpu_model[128];

while (fgets(line, sizeof(line), file) != NULL)
{	

	if (strncmp(line, "model name", 10) == 0)
	{
	
         if (sscanf(line, "model name : %127[^\n]", cpu_model) == 1)
			{
		
			printf("CPU: %s\n", cpu_model);
	
 			break;			


			}

		}

	}
fclose(file);

}

void get_process_info(void)
{

	DIR *dir = opendir("/proc");

	if (dir == NULL) {
		perror("Failed to open /proc");
		return;
	}
	struct dirent *entry;

	while ((entry = readdir(dir)) != NULL) {
		
	if (isdigit(entry->d_name[0])) {
		printf("%s\n", entry->d_name);


	}
	}
	
	closedir(dir);	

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
	get_memory_info();
	get_cpu_info();
    	get_process_info();

	return 0;
}


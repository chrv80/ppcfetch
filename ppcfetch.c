/*
  *	ppcfetch - a simple terminal tool to display information about powerpc mac computers.
  *	
  *	this software is released under MIT lisence.
  *
  *	by chrv80.	contact info: chrv80@gmail.com 
  */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

char uptime[100], ramSize[100], userName[100], comName[100],
	osName[100], osVersion[100], disk[100], kernel[100], 
	shell[50], cpu[60], model[100], date[60];


// Get user and host info
void getUserInfo() {
	FILE *uName;							//User name
	uName = popen("echo $USER", "r");
	fgets(userName, 100, uName);
	userName[strcspn(userName, "\n")] = '\0';
	pclose(uName);

	FILE *cName;
	cName = popen("scutil --get ComputerName", "r");		//Computer name
	fgets(comName, 100, cName);
	comName[strcspn(comName, "\n")] = '\0';
	pclose(cName);
}

// Get OS version
void getOSInfo() {
	FILE *OSName; 
	OSName = popen("/usr/libexec/PlistBuddy -c \"Print:ProductName\" /System/Library/CoreServices/SystemVersion.plist", "r");		//Mac OS X
	fgets(osName, 100, OSName);
	osName[strcspn(osName, "\n")] = '\0';
	pclose(OSName);

	FILE *OSVer;
	OSVer = popen("/usr/libexec/PlistBuddy -c \"Print:ProductVersion\" /System/Library/CoreServices/SystemVersion.plist", "r");		//version
	fgets(osVersion, 100, OSVer);
	osVersion[strcspn(osVersion, "\n")] = '\0';
	pclose(OSVer);
}


// Get kernel info
void getKernelInfo() {
	FILE *kernelInfo; 
	kernelInfo= popen("uname -rsm", "r");		//uname kernel info
	fgets(kernel, 100, kernelInfo);
	kernel[strcspn(kernel, "\n")] = '\0';
	pclose(kernelInfo);
}


// Get uptime info
void getUptime() {
	//local variables define and init
	char temp[100];
	char *up;
	
	FILE *uptimecmd; 
	uptimecmd= popen("uptime", "r");
	fgets(temp, 100, uptimecmd);
	pclose(uptimecmd);
	up=strtok(temp," ");
	up=strtok(NULL," ");
	up=strtok(NULL," ");
	sscanf(up,"%s",&uptime);
	uptime[strcspn(uptime,",")] = '\0';
	
}


// Get CPU info
void getCPUInfo() {
	FILE *cpuinfo = popen("machine", "r");		//on intel mac should return intel cpu info
	fgets(cpu, 60, cpuinfo);
	cpu[strcspn(cpu,"\n")] = '\0';
	pclose(cpuinfo);

	//PowerPC cpu info choise by type
	//info about CPU speed not found
	
	if (strcmp(cpu,"ppc750") == 0) {
		strcpy(cpu, "Power PC G3");
	}
	if (strcmp(cpu,"ppc7400") == 0) {
		strcpy(cpu, "Power PC G4");
	}
	if (strcmp(cpu,"ppc7450") == 0) {
		strcpy(cpu, "Power PC G4");
	}
	if (strcmp(cpu,"ppc970") == 0) {
		strcpy(cpu, "Power PC G5");
	}

	if (strcmp(cpu,"i486") == 0) {
		char *tok;
		cpuinfo = popen("sysctl -n machdep.cpu.brand_string","r");
		fgets(cpu, 60, cpuinfo);
		cpu[strcspn(cpu,"\n")] = '\0';
		tok=strtok(cpu," ");
		tok=strtok(NULL," ");
		tok=strtok(NULL," ");
		tok=strtok(NULL," ");
		tok=strtok(NULL," ");
		strcpy(cpu,tok);
		pclose(cpuinfo);
		
	}
	
	char freq[50] = {0};

	FILE *cpufreq = popen("sysctl -n hw.cpufrequency", "r");
	fgets(freq, 50, cpufreq);
	freq[strcspn(freq,"\n")] = '\0';
	pclose(cpufreq);

	long hz = atol(freq) / 1000000.0;
	if (hz < 1000){
		sprintf(cpu +strlen(cpu), " @ %.0f MHz", hz);
	} else {
		sprintf(cpu +strlen(cpu), " @ %.2f GHz", hz / 1000.0);
	}
	
	

}

void getModelInfo() {
	FILE *modelinfo = popen("sysctl -n hw.model", "r");	
	fgets(model, 100, modelinfo);
	model[strcspn(model,"\n")] = '\0';
	pclose(modelinfo);
}


// Get RAM info
void getRAMInfo() {
	FILE *totalRam;
	FILE *swapInfo;
	char temp[100];
	char totalSwap[50];
	char usedSwap[50];
	char *tok; 
	double ramSizeF = 0;
	totalRam= popen("sysctl hw.memsize", "r");	//total ram amount
	fgets(ramSize, 100, totalRam);
	pclose(totalRam);
	for(int i = 0; i < strlen(ramSize); i ++) {
		if(!isdigit(ramSize[i])) {
			ramSize[i]=' ';
		}
	}
	ramSizeF = atof(ramSize) / (1024*1024);
	sprintf(ramSize, "%.0f MB",ramSizeF);
	
	swapInfo = popen("sysctl vm.swapusage","r");
	fgets(temp,100,swapInfo);
	temp[strcspn(temp,"\n")] = '\0';
	pclose(swapInfo);
	tok=strtok(temp, " ");
	tok=strtok(NULL, " ");
	tok=strtok(NULL, " ");
	tok=strtok(NULL, " ");
	strcpy(totalSwap,tok);
	tok=strtok(NULL, " ");
	tok=strtok(NULL, " ");
	tok=strtok(NULL, " ");
	strcpy(usedSwap,tok);
	sprintf(ramSize + strlen(ramSize), ", Swap: %s/%s",usedSwap,totalSwap);
}


// Get shell info
void getShellInfo() {
	FILE *shellInfo;
	shellInfo = popen("echo $SHELL", "r");		//shell info
	fgets(shell, 50, shellInfo);
	shell[strcspn(shell,"\n")] = '\0';
	pclose(shellInfo);
}


// Get disk info
void getDiskInfo() {
	//local variables define and init
	char *percent;
	char temp[100];
	//int posToCopy;
	int i = 0;
	
	FILE *diskInfo;
	diskInfo= popen("df -h | sed '2!d'", "r");	//df -h for disk info
	fgets(temp, 100, diskInfo);
	pclose(diskInfo);
	
	percent = strtok(temp, " ");			//taking the correct token
	while((percent = strtok(NULL, " ")) != NULL){
		if(strstr(percent,"%")!=NULL){
			break;
		}
	}
	strncpy(disk,percent,5);
}


// Get date info
void getDate() {
	FILE *dateData; 
	dateData= popen("date", "r");
	fgets(date, 60, dateData);
	date[strcspn(date,"\n")] = '\0';
	pclose(dateData);
}

// program init
void init() 
{
	getUserInfo();
	getOSInfo();
	getDiskInfo();
	getKernelInfo();
	getShellInfo();
	getCPUInfo();
	getModelInfo();
	getRAMInfo();
	getUptime();
	getDate();
}

int main() 
{
	init();			//initialize program functions
	
	system("clear");	//clear terminal contents
	
	//print system info
	//used colors from retro apple logo
	
	printf("\n ____SystemInfo____\n\n");
	printf("							\n");
	printf("\x1b[32m                 /##/                  \n");
	printf("\x1b[32m                /###/                 \n");              
	printf("\x1b[32m               /##/                   User: %s  \n", userName); 
	printf("\x1b[32m      /########   /#########\\         Hostname: %s \n", comName);
	printf("\x1b[33m     /#######################\\        OS: %s %s        \n", osName, osVersion);
	printf("\x1b[33m    /#######################/         Kernel: %s     \n", kernel);
	printf("\033[1;31m    /######################/          Model: %s	\n", model);
	printf("\033[1;31m    /######################/          CPU: %s      \n", cpu);  
	printf("\033[0;31m    /#######################/         RAM: %s \n", ramSize);
	printf("\033[0;31m     /#######################/        Disk: %s\n", disk);        
	printf("\x1b[35m      /#####################/         Shell: %s      \n", shell); 
	printf("\x1b[35m       /###################/          Uptime: %s  \n", uptime);  
	printf("\x1b[36m        /#################/           Date: %s   \n", date);
	printf("\x1b[36m         /#####/   \\#####/                                                           \n\n");
	printf("\x1B[0m\n                                                                 \n");

	return 0;
}

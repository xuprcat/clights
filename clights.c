#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <signal.h>

static volatile int keepRunning = 1;

void intHandler(int dummy) {
    keepRunning = 0;
}

int strequal(char str1[],char str2[]){
    int i = 0;
    while (true) {
	if (str1[i] == '\0' && str1[i] == '\0'){
	    return 1;
	}
	else if( str1[i] != str2[i] ){
	    return 0;
	}
	i++;
    }
}

int len(char str[]){
    int i = 0;
    while (str[i] != '\0'){
	++i;
    }
    return i;
}

int main(int argc,char *argv[]){
    const char colours[][8] = {"\e[0;31m","\e[0;32m"};
    int offset = 1;
    char lightchar = '#';

    for (int i = 0;i<argc;++i){
	if (strequal(argv[i],"-h") || strequal(argv[i],"--help")){
	   printf("\
Usage: %s [options]\n\
\n\
Options:\n\
--help, h 	show this help screen\n\
-o [int]	offset lights on each row by the amount\n\
-c [char]	character for lights, default '#'\n\
		   ",argv[0]); 
	   return 0;
	}
	if (strequal(argv[i],"-o")){
	    if (i + 1 == argc){
		printf("Option %s requires an argument",argv[i]);
		return 0;
	    }
	    else {
		offset = atoi(argv[i+1]);
	    }
	}
	if (strequal(argv[i],"-c")){
	    if (i + 1 == argc){
		printf("Option %s requires an argument",argv[i]);
		return 0;
	    }
	    else {
		lightchar = argv[i+1][0];
	    }
	}
    }
    struct winsize w;
    ioctl(0, TIOCGWINSZ, &w);
    //printf ("lines %d\n", w.ws_row);
    //printf ("columns %d\n", w.ws_col);
    printf("\e[?25l"); //hide cursor
    char light[16];
    sprintf(light,"%c  ",lightchar);
    int lightlen = len(light);
    char output[w.ws_row*w.ws_col*8];
    signal(SIGINT,intHandler);
    while(keepRunning){
	printf("\033[2J\033[H"); //clear screen
	output[0] = '\0';
	//sprintf(output,"%soutput\n",output);
	for (int y = 0;(y+1)<w.ws_row;++y){
	    for (int i = 0; i <= (offset*y)%lightlen; ++i) {
	        sprintf(output,"%s ",output);
	    }
	    for (int x = 0;((x*lightlen)+lightlen*2)<w.ws_col;++x){
		sprintf(output,"%s%s%s",output,colours[rand()%2],light);
	    }
	    sprintf(output,"%s\n",output);
	}
	printf("%s",output);
	//printf("random\n");
	fflush(stdout);
	usleep(1000000);	
    }
    printf("\e[?25h"); //show cursor
    return 0;
}

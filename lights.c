#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>

int len(char str[]){
    int i = 0;
    while (str[i] != '\0'){
	++i;
    }
    return i;
}

int main(){
    struct winsize w;
    ioctl(0, TIOCGWINSZ, &w);
    printf ("lines %d\n", w.ws_row);
    printf ("columns %d\n", w.ws_col);
    printf("\e[?25l"); //hide cursor
    const char colours[][8] = {"\e[0;31m","\e[0;32m"};
    char output[100000] = "";
    int offset = 1;
    char light[] = "#  ";
    int lightlen = len(light);
    while(true){
	printf("\033[2J\033[H"); //clear screen
	output[0] = '\0';
	sprintf(output,"%soutput\n",output);
	for (int y = 0;(y+1)<w.ws_row;++y){
	    for (int i = 0; i <= (offset*y)%lightlen; ++i) {
	        sprintf(output,"%s ",output);
	    }
	    for (int x = 0;((x*lightlen)+lightlen*2)<w.ws_col;++x){
		sprintf(output,"%s%s%s",output,colours[rand()%2],light);
	    }
	    sprintf(output,"%s\n",output);
	}
	printf(output);
	fflush(stdout);
	usleep(1000000);	
    }
    return 0;
}

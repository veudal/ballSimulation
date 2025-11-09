#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <signal.h>

const double g = 25;
const double dt = 0.02;
const int space = 3;

struct Point {
	double x;
	double y;
	double v;
	int col;
};

struct Point *p;

double getAbs(double v) {
	if(v < 0){
		 v = -v;
	}
	return v;
}

int getTerminalPos(int dim, double val) {
	if(val >= dim)
		val = dim - 1;

	if(val < 0) {
		val = 0;
	}		
	return (int)val + 1;
}

void simulate(int h, int w, int col) {
	printf("\033[%d;%dH", getTerminalPos(h, p[col].y), getTerminalPos(w, p[col].x));
	printf(" "); // Clear ball from previous frame


	// Calculate physics
	p[col].v += g * dt;
	p[col].y += p[col].v * dt;
	p[col].x = col * space;
	if(p[col].y >= h - 1) {
		p[col].y = h - 1;
		p[col].v = -p[col].v * 0.95;
	
		if(getAbs(p[col].v) < 1.5) {
			p[col].y = 0;
		}
	}
	
	// Move cursor to (y, x)
	printf("\x1b[9%dm", p[col].col);
	printf("\033[%d;%dH", getTerminalPos(h, p[col].y),  getTerminalPos(w, p[col].x));
	printf("●");
}

void cleanup(int sig) {
    printf("\e[?25h"); // Show cursor again
    printf("\033[0m"); // Reset color
    printf("\033[2J"); // Clear screen
    fflush(stdout);
    free(p);
    exit(0);
}

int main() {
	printf("\033[2J"); // Clear the entire screen
	printf("\e[?25l"); // Hide cursor
	signal(SIGINT, cleanup);
	
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

	int length = w.ws_col / space;
	p = malloc(sizeof(struct Point) * length);

	for(int i = 0; i < length; i++) {
		p[i].y = i*4  % (w.ws_row - 5); // Set starting positions to balls (at least 5 over the bottom)
		p[i].col = i % 7 + 1; // bright terminal colors 91 - 97
		p[i].v = 2; // Starting speed
	}
	while(1) {
		for(int i = 0; i < length; i++) {
				simulate(w.ws_row, w.ws_col, i);
		}
		fflush(stdout);
		usleep(10000);
	}
	return 0;
}

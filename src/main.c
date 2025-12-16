#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

//ANSI Escape Codes
#define HOME "\e[H"
#define NEW_LINE "\e[1E"
#define ANSI_RESET "\e[0m"

//Graphics Junk
#define PIXEL_SPACES "  "
#define CENTERING_SPACES_1 "              "
const char *sprite0_path = "0.data";
const char *sprite1_path = "1.data";
const char sprite_width = 30;

void draw(unsigned char *graphic, int length_of_file){
	for(int i=0; i < length_of_file; i+=3){
		if ((i % (sprite_width*3)) == 0){
			printf(NEW_LINE);
		}
		printf("\e[7m\e[38;2;%d;%d;%dm%s", graphic[i], graphic[i+1], graphic[i+2], PIXEL_SPACES);
	}
	return;
}

int main(){
	//Reading ani frames
	FILE * sprite0_file;
	FILE * sprite1_file;
	sprite0_file = fopen (sprite0_path, "rb");
	sprite1_file = fopen (sprite1_path, "rb");
	if (sprite0_file == NULL || sprite1_file == NULL){
		printf("Error! Can't Open Graphic!\n");
		return 1;
	}
	printf("Graphic Opened! :)\n");

	//Setting up Ncurses
	initscr();
	raw();
	nodelay(stdscr, TRUE);
	cbreak;
	noecho();
	keypad(stdscr, TRUE);

	//Getting length of ani frame files
	fseek(sprite0_file, 0, SEEK_END);
	int length_of_file = ftell(sprite0_file);
	fseek(sprite0_file, 0, SEEK_SET);

	//Reading ani frames into heap
	unsigned char *sprite0 = (char *)malloc(length_of_file);
	fread(sprite0, 1, length_of_file, sprite0_file);
	unsigned char *sprite1 = (char *)malloc(length_of_file);
	fread(sprite1, 1, length_of_file, sprite1_file);

	printf(HOME);
	printf("%sAnimation Demo by Enzo A Person", CENTERING_SPACES_1);

	//Doing stuff withit
	float time = 0.0;
	float frame_counter = 0.0;
	char frame = 0;
	int secs;
	char c = EOF;
	while (c == EOF){
		c = getch();
		time = clock(); time /= CLOCKS_PER_SEC;
		secs = time;
		frame_counter = time - secs;
		if (frame_counter < 0.5){
			if (frame == 1){
				frame = 0;
				draw(sprite1, length_of_file);
				printf("%s%sPress any key to quit", NEW_LINE, ANSI_RESET);
			}
		}else{
			if (frame == 0){
				frame = 1;
				draw(sprite0, length_of_file);
				printf("%s%sPress any key to quit", NEW_LINE, ANSI_RESET);
			}
		}
		printf(HOME);

	}
	//Free the heap and ani files
	free(sprite0);
	free(sprite1);
	fclose(sprite0_file);
	fclose(sprite1_file);

	//Quit
	endwin();
	printf("\e[0m\e[2J\e[H"); //Clear screen and return to home
	return 0;

}

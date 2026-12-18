/* The weather of a race (weather.c) */
#ifndef WEATHER_H
#define WEATHER_H
enum { COURSES_WITH_WEATHER = 10 };
extern int opt_weather[COURSES_WITH_WEATHER]; /* settings.c, by course: these */
enum { WEATHER_RANDOM, WEATHER_ORIGINAL, WEATHER_SUNNY, WEATHER_LIGHT_SNOW, WEATHER_HEAVY_SNOW, WEATHER_RAIN };

typedef struct {
    float tint[3];                  /* times this is the colour of all that is from the 3D maths */
    float haze[3];                  /* what is far away goes over into this colour: */
    float start, thick, most, sky;  /* from this distance on, how fast, how much at most; and the sky, 0-1 */
} WeatherLook;
const WeatherLook *weather_look(void); /* for the frame that is drawn now; NULL = as the game has it */

/* A flake or a drop, as it is in the race's packets: for the GPU a quad of one colour, here what it really is */
enum { FLAKE_CODE = 0x2B, FLAKE_MARK = 0x454B414C };
typedef struct {
    unsigned tag, colour, xy[4];    /* 5 words for the GPU */
    unsigned mark;
    float x0, y0, x1, y1;           /* from where to where, from the middle of the screen */
    float half, alpha;              /* half its width; 0-1 */
} Flake;

void weather_sound(int *left, int *right); /* sound.c: the rain, for each sample (44100 a second) */
#endif

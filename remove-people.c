#include <stdio.h>
#include <stdlib.h>

#define PHOTOS 15
#define WIDTH 1280
#define HEIGHT 720

void sort(int numbers[], int count) {
  for (int i = 0; i < count; i++)
    for (int j = 0; j < count; j++)
      if (numbers[j] < numbers[i]) { // wrong order: swap them
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
      }
}

FILE *open_photo(int number) {
  char name[50];
  snprintf(name, sizeof(name), "photos/%02d.ppm", number);
  FILE *photo = fopen(name, "rb");
  if (photo == NULL) {
    printf("cannot open %s\n", name);
    exit(1);
  }

  int width = 0;
  int height = 0;
  int biggest = 0;
  fscanf(photo, "P6 %d %d %d", &width, &height, &biggest);
  fgetc(photo); // skip the new line after the label
  if (width != WIDTH || height != HEIGHT || biggest != 255) {
    printf("%s must be a %d x %d PPM photo\n", name, width, height);
    exit(1);
  }
  return photo;
}

int main(void) {
  // steo 1: open all the photos
  FILE *photos[PHOTOS];
  for (int p = 0; p < PHOTOS; p++)
    photos[p] = open_photo(p + 1);

  // step 2: start the new photo with the same label
  FILE *result = fopen("empty.ppm", "wb");
  if (result == NULL) {
    printf("cannot make empty.ppm\n");
    exit(1);
  }
  fprintf(result, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

  // step 3: for every number read it from all the 15 photos and write
  int total = WIDTH * HEIGHT * 3;
  for (int i = 0; i < total; i++) {

    int numbers[PHOTOS];
    for (int p = 0; p < PHOTOS; p++) {
      numbers[p] = fgetc(photos[p]);
    }
    sort(numbers, PHOTOS);
    int middle = numbers[PHOTOS / 2];
    fputc(middle, result); // keep the number from photo 1
  }

  // step 4: close everything
  for (int p = 0; p < PHOTOS; p++)
    fclose(photos[p]);

  fclose(result);
  printf("Done! look at empty.ppm!\n");
  return 0;
}

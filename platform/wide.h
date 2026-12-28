/* wide.h - a picture that is wider than 4:3 */
#ifndef WIDE_H
#define WIDE_H

/* How much there is to see on each side of the 640 x 480 picture, in its pixels */
int WideMargin(void);
/* After this, until the variables are put back, the race is drawn for the whole width. */
void WideDrawing(void);

#endif

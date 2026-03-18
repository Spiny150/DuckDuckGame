#ifndef TOOLBOX_H
#define TOOLBOX_H

#define DELETE(val) { if ( val != NULL)  { free (val); val = NULL;} }

#define NEW(type, val) { if (val != NULL) free(val);  val =  ( type*) malloc( sizeof(type)) ;if (val==NULL) { fprintf(stderr, "L'allocation de mémoire à échoué.\n");exit(132);}}

float lerp(float a, float b, float f);
double flattened_function(double x, double limit, double slope_factor, double transition_smoothness);

#endif
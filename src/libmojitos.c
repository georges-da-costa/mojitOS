#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

#include <stdio.h>

#define OPTPARSE_IMPLEMENTATION
#define OPTPARSE_API static
#include "optparse.h"

#include "libmojitos.h"

typedef unsigned int (*initializer_t)(char *, void **);
typedef void (*labeler_t)(const char **, void *);
typedef unsigned int (*getter_t)(uint64_t *, void *);
typedef void (*cleaner_t)(void *);

struct Sensor {
    initializer_t init;
    getter_t get;
    cleaner_t clean;
    labeler_t label;
    int nb_opt;
};
typedef struct Sensor Sensor;

int nb_defined_sensors = 0;
int nb_defined_options = 0;

typedef struct optparse_long Optparse;

#include "sensors.h"


Sensor sensors[NB_SENSOR];
Optparse _moj_opts[NB_SENSOR_OPT + 1];
  
unsigned int nb_sources = 0;
unsigned int nb_sensors = 0; // might have multiple sensors per source
const char **labels = NULL;
uint64_t *values = NULL;
void **states = NULL;
getter_t *getter = NULL;
cleaner_t *cleaner = NULL;

void add_source(Sensor *cpt, char *arg)
{
    nb_sources++;
    initializer_t init = cpt->init;
    labeler_t labeler = cpt->label;
    getter_t get = cpt->get;
    cleaner_t clean = cpt->clean;

    states = (void**) realloc(states, nb_sources * sizeof(void *));
    int nb = init(arg, &states[nb_sources - 1]);

    if (nb == 0) {
        nb_sources--;
        states = (void**) realloc(states, nb_sources * sizeof(void *));
        return;
    }

    getter = (getter_t*) realloc(getter, nb_sources * sizeof(void *));
    getter[nb_sources - 1] = get;
    cleaner = (cleaner_t*) realloc(cleaner, nb_sources * sizeof(void *));
    cleaner[nb_sources - 1] = clean;

    labels = (const char**) realloc(labels, (nb_sensors + nb) * sizeof(char *));
    labeler(labels + nb_sensors, states[nb_sources - 1]);

    values = (uint64_t*) realloc(values, (nb_sensors + nb) * sizeof(uint64_t));
    nb_sensors += nb;
}

#define Verbose 0

int moj_init(char **argv, int *ERROR) {
  init_sensors(_moj_opts, sensors, NB_SENSOR_OPT, 0, &nb_defined_sensors);
  nb_defined_options = NB_SENSOR_OPT;
  
  int opt;
  struct optparse options;
  optparse_init(&options, argv);
  
  int n_tested_sensors = 0;
  int ismatch = 0;

  while ((opt = optparse_long(&options, _moj_opts, NULL)) != -1) {
    if (Verbose == 1){
      printf("# Wanted sensor(s) %s - opt: %d\n", options.optarg, opt);
    }
  
    //int ismatch = 0;
    ismatch = 0;
    int opt_idx = 0;

    for (int s_idx = 0; s_idx < NB_SENSOR && !ismatch; s_idx++) {
    if (Verbose == 1){
      printf("## Loop number %d - sensors[s_idx].nb_opt %d\n", s_idx, sensors[s_idx].nb_opt);
    }
      
      for (int j = 0; j < sensors[s_idx].nb_opt; j++) {
          if (Verbose == 1){
            printf("Current sensor %d - %s - %s\n", _moj_opts[opt_idx].shortname, _moj_opts[opt_idx].longname, options.optarg);
          }
        n_tested_sensors ++; 
        
        if (opt == _moj_opts[opt_idx].shortname) {
          if (Verbose){
            printf("%s %s\n", _moj_opts[opt_idx].longname, options.optarg);}
          
          if (_moj_opts[opt_idx].fn != NULL) {
            (void) _moj_opts[opt_idx].fn(NULL, 0);
            ismatch = 1;
            //printf("First condition\n");
            break;
          } else {
            //printf("Second condition %d found %s wanted %s\n", s_idx, _moj_opts[opt_idx].longname, options.optarg);
            add_source(&sensors[s_idx], options.optarg);
            ismatch = 1;
            break;
          }
	      }
        opt_idx++;
      }
    }
     if (Verbose == 1){
    printf("Is matched? %d - n_tested_sensors %d - n_sensors %d\n", ismatch, n_tested_sensors, nb_sensors);}
  }
  if (ismatch == 0 ){
    if (Verbose){
      printf("ERROR - no match lately\n");}
    *ERROR = 1;
  }

  if (nb_sensors == 0 ){
    if (Verbose){
      printf("ERROR - no sensor\n");}      
    *ERROR = 1;
  }

  if (Verbose == 1){
  printf("Nb sensors: %d\n", nb_sensors);}

  return nb_sensors;
}


void moj_clean(void) {
    for (unsigned int i = 0; i < nb_sources; i++) {
        cleaner[i](states[i]);
    }

    if (nb_sources > 0) {
        free(getter);
        free(cleaner);
        free(labels);
        free(values);
        free(states);
    }
}

const char **moj_labels(void) {
  return labels;
}

uint64_t* moj_get_values(void) {
  unsigned int current = 0;

  for (unsigned int i = 0; i < nb_sources; i++) {
    current += getter[i](&values[current], states[i]);
  }
  return values;
}


#ifndef INTERNAL_H
#define INTERNAL_H

#include "pawlib.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void paw_print_status( process *p );
int  paw_send_core( process *p, data d );

#endif

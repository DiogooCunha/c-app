#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "contact.h"

struct Contact {
    char* name;
    char* number;
    int age;
};

#define MIN_CONTACT_AGE 0
#define MAX_CONTACT_AGE 120

int is_valid_contact_age(int age) {
    return age >= MIN_CONTACT_AGE && age <= MAX_CONTACT_AGE;
}

Contact* create_contact(char* name, char* number, int age) {
    if (!is_valid_contact_age(age)) {
        return NULL;
    }

    Contact* self = malloc(sizeof(Contact));

    if (self) {
        self->number = strdup(number);
        self->name = strdup(name);
        self->age = age;
    }

    return self;
}

void destroy_contact(Contact* self) {
    free(self->name);
    free(self->number);
    free(self);
}

char* get_contact_name(Contact* self) {
    return self->name;
}

void set_contact_name(Contact* self, char* name) {
    free(self->name);
    self->name = strdup(name);
}

char* get_contact_number(Contact* self) {
    return self->number;
}

void set_contact_number(Contact* self, char* number) {
    free(self->number);
    self->number = strdup(number);
}

int get_contact_age(Contact* self) {
    return self->age;
}

int set_contact_age(Contact* self, int age) {
    if (!is_valid_contact_age(age)) {
        return -1;
    }

    self->age = age;
    return 0;
}
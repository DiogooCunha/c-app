#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "contact.h"
#include "agenda.h"

static void test_is_valid_contact_age_boundaries(void) {
    assert(!is_valid_contact_age(-1));
    assert(is_valid_contact_age(0));
    assert(is_valid_contact_age(120));
    assert(!is_valid_contact_age(121));
}

static void test_create_contact_accepts_boundary_ages(void) {
    Contact* newborn = create_contact("Ana", "111", 0);
    Contact* oldest = create_contact("Bia", "222", 120);

    assert(newborn != NULL);
    assert(oldest != NULL);
    assert(get_contact_age(newborn) == 0);
    assert(get_contact_age(oldest) == 120);

    destroy_contact(newborn);
    destroy_contact(oldest);
}

static void test_create_contact_rejects_invalid_ages(void) {
    assert(create_contact("Ana", "111", -1) == NULL);
    assert(create_contact("Ana", "111", 121) == NULL);
}

static void test_set_contact_age(void) {
    Contact* contact = create_contact("Ana", "111", 30);
    assert(contact != NULL);

    assert(set_contact_age(contact, 31) == 0);
    assert(get_contact_age(contact) == 31);

    assert(set_contact_age(contact, -1) == -1);
    assert(get_contact_age(contact) == 31);

    assert(set_contact_age(contact, 121) == -1);
    assert(get_contact_age(contact) == 31);

    destroy_contact(contact);
}

static void test_export_to_csv_writes_age_column(void) {
    const char* expected[] = {
        "ID,Name,Number,Age\n",
        "0,Ana,111,0\n",
        "1,Bia,222,120\n",
    };
    char line[256];
    size_t count = 0;

    Agenda* agenda = create_agenda();
    assert(agenda != NULL);
    add_contact(agenda, create_contact("Ana", "111", 0));
    add_contact(agenda, create_contact("Bia", "222", 120));

    export_to_csv(agenda);

    FILE* file = fopen("agenda.csv", "r");
    assert(file != NULL);
    while (fgets(line, sizeof(line), file) != NULL) {
        assert(count < sizeof(expected) / sizeof(expected[0]));
        assert(strcmp(line, expected[count]) == 0);
        count++;
    }
    fclose(file);
    remove("agenda.csv");

    assert(count == sizeof(expected) / sizeof(expected[0]));
    destroy_agenda(agenda);
}

int main(void) {
    test_is_valid_contact_age_boundaries();
    test_create_contact_accepts_boundary_ages();
    test_create_contact_rejects_invalid_ages();
    test_set_contact_age();
    test_export_to_csv_writes_age_column();

    printf("All tests passed.\n");
    return 0;
}

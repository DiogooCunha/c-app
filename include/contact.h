#ifndef CONTACT_H
#define CONTACT_H

typedef struct Contact Contact;

/**
 * @brief Creates a new contact
 *
 * @param name The contact's name
 * @param number The contact's phone number
 * @param age The contact's age, in whole years (0 to 120)
 * @return Pointer to the new contact, or NULL if the age is invalid or malloc fails
 * @see is_valid_contact_age
 */
Contact* create_contact(char* name, char* number, int age);

/**
 * @brief Checks whether an age is valid for a contact
 *
 * @param age The age to check, in whole years
 * @return Non-zero if the age is between 0 and 120 (inclusive), 0 otherwise
 */
int is_valid_contact_age(int age);

/**
 * @brief Frees all memory associated with a contact
 *
 * @param self Pointer to the contact to destroy 
 */
void destroy_contact(Contact* self);

/**
 * @brief Returns the contact name
 *
 * @param self Pointer to the contact
 * @return The contact's name
 */
char* get_contact_name(Contact* self);

/**
 * @brief Sets the contact name
 *
 * @param self Pointer to the contact
 * @param name New name
 */
void set_contact_name(Contact* self, char* name);

/**
 * @brief Returns the contact phone number
 *
 * @param self Pointer to the contact
 * @return The contact's phone number
 */
char* get_contact_number(Contact* self);

/**
 * @brief Sets the contact name
 *
 * @param self Pointer to the contact
 * @param number New phone number
 */
void set_contact_number(Contact* self, char* number);

/**
 * @brief Returns the contact age
 *
 * @param self Pointer to the contact
 * @return The contact's age, in whole years
 */
int get_contact_age(Contact* self);

/**
 * @brief Sets the contact age
 *
 * @param self Pointer to the contact
 * @param age New age, in whole years (0 to 120)
 * @return 0 on success, -1 if the age is invalid
 * @note On -1 the contact is not modified
 * @see is_valid_contact_age
 */
int set_contact_age(Contact* self, int age);

#endif // CONTACT_H
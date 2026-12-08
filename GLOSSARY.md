# c-app

A console address book: the user keeps a list of people and their phone numbers during a session and can export it to CSV.

## Language

**Agenda**:
The in-memory collection of **Contacts** the user manages during one run of the app.
_Avoid_: Address book, phonebook, list

**Contact**:
A person kept in the **Agenda**, identified to the user by name, with a phone number and an **Age**.
_Avoid_: User, person, entry

**Age**:
How old a **Contact** is, in whole years, as typed by the user when the **Contact** is added (0–120). It is a stated value, not derived from a birth date, so it does not change on its own.
_Avoid_: Birth date, idade (in code)

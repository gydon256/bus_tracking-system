Feature: User Authentication
  As a customer of Trinity Travels Bus Company
  I want to register and securely log in to the booking system
  So that I can book, view, and manage my bus trips

  Background:
    Given the Trinity Travels booking system is online
    And the user database is available

  Scenario: New customer registers successfully
    Given an unregistered customer with email "alice@example.com"
    When the customer registers with the following details:
      | fullName       | phone        | password    |
      | Alice Nakato   | +256770111222 | Str0ng#Pass |
    Then the system should create a new customer account
    And the system should send a verification code to "+256770111222"
    And the response should be "REGISTRATION_SUCCESS"

  Scenario: Registered customer logs in with valid credentials
    Given a registered customer with email "alice@example.com" and password "Str0ng#Pass"
    When the customer logs in with email "alice@example.com" and password "Str0ng#Pass"
    Then the system should authenticate the customer
    And the response should be "LOGIN_SUCCESS"
    And a session token should be issued

  Scenario: Login fails with invalid password
    Given a registered customer with email "alice@example.com" and password "Str0ng#Pass"
    When the customer logs in with email "alice@example.com" and password "WrongPass"
    Then the system should reject the login attempt
    And the response should be "INVALID_CREDENTIALS"

  Scenario: Account is locked after 5 failed attempts
    Given a registered customer with email "alice@example.com" and password "Str0ng#Pass"
    When the customer attempts to log in with a wrong password 5 times
    Then the account should be locked for 15 minutes
    And the response should be "ACCOUNT_LOCKED"

  Scenario Outline: Reject weak passwords during registration
    Given an unregistered customer with email "<email>"
    When the customer registers with password "<password>"
    Then the response should be "WEAK_PASSWORD"

    Examples:
      | email              | password |
      | bob@example.com    | 123      |
      | carol@example.com  | password |
      | dan@example.com    | abc12    |

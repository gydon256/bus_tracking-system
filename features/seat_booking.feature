Feature: Seat Booking
  As an authenticated customer
  I want to search for trips and book a seat
  So that I can travel with Trinity Travels Bus Company

  Background:
    Given the Trinity Travels booking system is online
    And the following trip exists:
      | tripId | origin   | destination | type    | date       | departure | bus     |
      | T101   | Kampala  | Mbarara     | EXPRESS | 2026-05-20 | 08:00     | UAA123X |
    And the bus "UAA123X" has 40 seats with 20 currently free

  Scenario: Customer searches for an available trip
    Given the customer "alice@example.com" is logged in
    When the customer searches for trips from "Kampala" to "Mbarara" on "2026-05-20"
    Then the search results should contain trip "T101"
    And the trip type should be "EXPRESS"
    And the number of free seats should be 20

  Scenario: Customer books a free seat successfully
    Given the customer "alice@example.com" is logged in
    And seat "12A" on trip "T101" is free
    When the customer books seat "12A" on trip "T101"
    Then the booking status should be "RESERVED"
    And seat "12A" on trip "T101" should be marked as occupied
    And a booking reference should be generated

  Scenario: Customer cannot book an already occupied seat
    Given the customer "alice@example.com" is logged in
    And seat "12A" on trip "T101" is already booked
    When the customer books seat "12A" on trip "T101"
    Then the booking should be rejected
    And the response should be "SEAT_UNAVAILABLE"

  Scenario: Unauthenticated user cannot book a seat
    Given no user is logged in
    When a user attempts to book seat "12A" on trip "T101"
    Then the booking should be rejected
    And the response should be "AUTH_REQUIRED"

  Scenario: Normal trip stops at intermediate stations
    Given a trip "T202" of type "NORMAL" from "Kampala" to "Gulu"
    When the customer views the schedule for trip "T202"
    Then the schedule should include intermediate stations
      | station |
      | Luwero  |
      | Karuma  |
      | Kamdini |

  Scenario: Express trip does not stop at intermediate stations
    Given a trip "T101" of type "EXPRESS" from "Kampala" to "Mbarara"
    When the customer views the schedule for trip "T101"
    Then the schedule should contain no intermediate stations

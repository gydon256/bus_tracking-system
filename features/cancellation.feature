Feature: Booking Cancellation and No-Show Handling
  As Trinity Travels Bus Company
  I want to enforce the cancellation policy
  So that unpaid no-show seats can be resold and paid seats remain protected

  Background:
    Given the Trinity Travels booking system is online
    And the customer "alice@example.com" has a reservation "BK-0001" for seat "12A" on trip "T101"
    And trip "T101" departs at "2026-05-20 08:00"

  Scenario: Customer cancels an unpaid reservation before deadline
    Given booking "BK-0001" has status "RESERVED_UNPAID"
    And the current time is "2026-05-20 05:00"
    When the customer cancels booking "BK-0001"
    Then the booking status should be "CANCELLED"
    And seat "12A" on trip "T101" should be marked as free
    And the response should be "CANCELLATION_SUCCESS"

  Scenario: System auto-cancels an unpaid no-show one hour before trip
    Given booking "BK-0001" has status "RESERVED_UNPAID"
    And the customer has not checked in
    And the current time is "2026-05-20 07:00"
    When the auto-cancellation job runs
    Then booking "BK-0001" should be cancelled by the system
    And seat "12A" should become available for resale
    And the response should be "AUTO_CANCELLED_NO_SHOW"

  Scenario: System does not auto-cancel a paid booking
    Given booking "BK-0001" has status "CONFIRMED"
    And the current time is "2026-05-20 07:00"
    When the auto-cancellation job runs
    Then booking "BK-0001" should remain "CONFIRMED"

  Scenario: Customer cannot cancel after picking Cash-on-boarding once confirmed at boarding
    Given booking "BK-0001" has status "CONFIRMED" via "CASH_ON_BOARDING"
    When the customer attempts to cancel booking "BK-0001"
    Then the cancellation should be rejected
    And the response should be "CANNOT_CANCEL_PAID_BOOKING"

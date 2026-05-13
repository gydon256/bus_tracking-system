Feature: Payment Processing
  As an authenticated customer with a reserved seat
  I want to pay using VISA, Mobile Money or Cash on boarding
  So that my booking is confirmed under the company policy

  Background:
    Given the Trinity Travels booking system is online
    And the customer "alice@example.com" has a reservation "BK-0001" for seat "12A" on trip "T101"
    And the fare for trip "T101" is 35000 UGX

  Scenario: Successful VISA card payment confirms booking
    Given the customer has a valid VISA card ending with "4242"
    When the customer pays 35000 UGX for booking "BK-0001" using "VISA"
    Then the payment gateway should approve the transaction
    And the booking status should be "CONFIRMED"
    And the response should be "PAYMENT_SUCCESS"

  Scenario: Successful Mobile Money payment confirms booking
    Given the customer has Mobile Money account "+256770111222"
    When the customer pays 35000 UGX for booking "BK-0001" using "MOBILE_MONEY"
    Then the Mobile Money gateway should approve the transaction
    And the booking status should be "CONFIRMED"
    And the response should be "PAYMENT_SUCCESS"

  Scenario: Cash-on-boarding option keeps booking unpaid until trip day
    When the customer selects "CASH_ON_BOARDING" for booking "BK-0001"
    Then the booking status should be "RESERVED_UNPAID"
    And the response should be "AWAITING_BOARDING_PAYMENT"

  Scenario: Failed VISA payment leaves booking unpaid
    Given the customer has an expired VISA card
    When the customer pays 35000 UGX for booking "BK-0001" using "VISA"
    Then the payment gateway should decline the transaction
    And the booking status should remain "RESERVED_UNPAID"
    And the response should be "PAYMENT_FAILED"

  Scenario: A confirmed paid booking cannot be cancelled
    Given booking "BK-0001" has status "CONFIRMED"
    When the customer attempts to cancel booking "BK-0001"
    Then the cancellation should be rejected
    And the response should be "CANNOT_CANCEL_PAID_BOOKING"

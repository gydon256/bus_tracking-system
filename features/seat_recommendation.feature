Feature: AI-Powered Seat Recommendation
  As an authenticated customer choosing a seat
  I want the system to recommend the best seats based on my preferences
  So that I get a comfortable ride that matches my needs

  Background:
    Given the Trinity Travels booking system is online
    And bus "UAA123X" has a 10-row by 4-column seat layout
    And the door is at the front of the bus

  Scenario: Recommend a window seat near the front for a quiet ride
    Given the following customer preferences:
      | windowPreferred | comfortZone | preferLowOccupancy | preferQuickExit |
      | true            | FRONT       | true               | false           |
    And 30% of the seats are randomly occupied
    When the AI recommender suggests the top 3 seats
    Then all recommended seats should be window seats
    And all recommended seats should be in the FRONT zone
    And no recommended seat should have more than 2 occupied neighbours

  Scenario: Recommend aisle seats near the door when quick exit is preferred
    Given the following customer preferences:
      | windowPreferred | comfortZone | preferLowOccupancy | preferQuickExit |
      | false           | ANY         | false              | true            |
    When the AI recommender suggests the top 3 seats
    Then all recommended seats should be close to the door
    And no recommended seat should be a window seat

  Scenario: Recommend middle-zone seats for a stable ride
    Given the following customer preferences:
      | windowPreferred | comfortZone | preferLowOccupancy | preferQuickExit |
      | true            | MIDDLE      | true               | false           |
    When the AI recommender suggests the top 3 seats
    Then all recommended seats should be in the MIDDLE zone

  Scenario: Return empty list when no seats are free
    Given all seats on bus "UAA123X" are occupied
    When the AI recommender suggests the top 3 seats
    Then the recommendation list should be empty
    And the response should be "NO_SEATS_AVAILABLE"

  Scenario: Recommendation includes a human-readable explanation
    Given the following customer preferences:
      | windowPreferred | comfortZone | preferLowOccupancy | preferQuickExit |
      | true            | FRONT       | true               | false           |
    When the AI recommender suggests the top 1 seat
    Then the recommendation should include a non-empty explanation string

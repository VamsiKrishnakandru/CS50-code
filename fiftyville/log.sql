-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Going through the crime scene reports and identifying the ones that took place on 28th July, 2023 and on Humphrey Street.
-- Theft of the CS50 duck took place at 10:15am at the Humphrey Street bakery. Interviews were conducted today with three witnesses.
SELECT *
    FROM crime_scene_reports
    WHERE year = 2023
    AND month = 7
    AND day = 28
    AND street = 'Humphrey Street';

-- Going through the interviews I identified three transcripts which where related to the crime using the bakery keyword.
-- Sometime within ten minutes, thief gets into a car. Security footage from the bakery parking lot, look for cars that left the parking lot in that time frame.
-- Earlier this morning, I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.
-- Thief was leaving the bakery -> talked for less than a minute. The thief say that -> planning to take the earliest flight out of Fiftyville tomorrow. Person on the other end to purchase the flight ticket.
SELECT *
    FROM interviews
    WHERE transcript LIKE '%bakery%'
    AND day = 28;

-- Using the 1st transcript getting the list of names and ids that left the parking lot within the mentioned time frame.
SELECT id, name
    FROM people
    WHERE license_plate IN (
        SELECT license_plate
        FROM bakery_security_logs
        WHERE year = 2023
        AND month = 7
        AND day = 28
        AND hour = 10
        AND minute BETWEEN 15 AND 25);

-- Using the 2nd transcript get the list of all names who have used the atm to withdraw cash and fit the time line and location.
SELECT name
    FROM people
    JOIN bank_accounts ON person_id = people.id
    WHERE bank_accounts.account_number IN (
        SELECT account_number
        FROM atm_transactions
        WHERE year = 2023
        AND month = 7
        AND day = 28
        AND atm_location = 'Leggett Street'
        AND transaction_type = 'withdraw');

-- Bruce, Diana, Iman, Luca are the four common names identified from above two searches.

-- Using the 3rd transcript identifying the person who called during that time frame and talked less than 1 minute
SELECT name
    FROM people
    WHERE phone_number IN (
        SELECT CALLER
        FROM phone_calls
        WHERE year = 2023
        AND month = 7
        AND day = 28
        AND duration < 60);

-- 2 names are matching in all three scenarios -> Bruce, Diana.

-- In the third transcript using the aeroplane tickets getting the flight id.
SELECT flights.id
    FROM flights
    JOIN airports ON origin_airport_id = airports.id
    WHERE city = 'Fiftyville'
    AND day = 29
    ORDER BY hour ASC, minute ASC LIMIT 1;

-- Using above query found the id of the earliest flight -> 36
-- Using the flight ID finding the list passengers who are on the flight
SELECT name
    FROM people
    WHERE passport_number IN (
        SELECT passport_number
        FROM passengers
        WHERE flight_id = 36);

-- The only person who is satisfying all the transcripts and is a passenger on the flight is Bruce.
-- Answer 1 is Bruce
-- Using the flight id I can find the desination city
SELECT city
    FROM airports
    WHERE airports.id IN (
        SELECT destination_airport_id
        FROM flights
        WHERE flights.id = 36);

-- Answer 2 is New York City
-- Using the culprit 1 and call logs, I will find culprit 2.
SELECT name
    FROM people
    JOIN phone_calls ON receiver = people.phone_number
    WHERE caller IN (
        SELECT phone_number
        FROM people
        WHERE name = 'Bruce')
    AND day = 28
    AND duration < 60;

-- Answer 3 is Robin



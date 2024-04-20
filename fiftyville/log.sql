-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Going through the crime scene reports and identifying the ones that took place on 28th July, 2023 and on Humphrey Street.
SELECT *
    FROM crime_scene_reports
    WHERE year = 2023
    AND month = 7
    AND day = 28
    AND street = 'Humphrey Street';

-- Getting the id of the specific crime related to stolen CS50 duck.
 SELECT id
 FROM crime_scene_reports
 WHERE description LIKE '%CS50 duck%';

-- Going through the interviews I identified three transcripts which where related to the crime.
-- Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away. If you have security footage from the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.
-- I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery, I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.
-- As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call, I heard the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other end of the phone to purchase the flight ticket.
SELECT *
    FROM interviews
    WHERE year = 2023
    AND month = 7
    AND day = 28;

-- Using the third transcript to identify the exact time at which 

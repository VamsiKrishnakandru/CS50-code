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

-- Going through the 

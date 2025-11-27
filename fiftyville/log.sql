-- Keep a log of any SQL queries you execute as you solve the mystery.

-- First saw crime report for info and found it happend at 10:15 at bakery
SELECT * FROM crime_scene_reports WHERE day = 28 AND month = 7 AND year = 2024 AND street = 'Humphrey Street';

-- Saw what the witnesses had to say
SELECT transcript FROM interviews WHERE day = 28 AND month = 7 AND year = 2024;

-- acc to first witness the theif left within 10 mins in a car. So I found details of cars that left withinn 10 mins of 10:15.
SELECT * FROM people WHERE license_plate
IN (SELECT license_plate FROM bakery_security_logs WHERE day = 28 AND month = 7 AND year = 2024 AND hour = 10 AND minute > 15 AND minute < 25 AND activity = 'exit');

-- The 2nd witness said that earlier in the morning the theif withdrew some money from the atm at legget street. So I saw data of atm transactions
SELECT * FROM bank_accounts JOIN people ON people.id = bank_accounts.person_id WHERE bank_accounts.account_number IN
(SELECT account_number FROM atm_transactions WHERE day = 28 AND month = 7 AND year = 2024 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw');

-- The 3rd witness told that the theif called someone and talked for less than a minute while leaving the bakery and was going on the earliest flight the next day.
SELECT * FROM phone_calls WHERE day = 28 AND month = 7 AND year = 2024 AND duration < 60;

-- From the previous 3 commands, the suspects came down to 2 people, Bruce and Diana. Actually, while investigatng the first time, I did not give attention
-- to the fact that the theif left the bakery within 10 mins, so taylor also became a suspect. But later I found that out so no need to care abt taylor now
SELECT * FROM passengers WHERE passport_number IN (SELECT passport_number FROM people WHERE name IN ('Bruce', 'Diana', 'Taylor'));

-- From the above commmand we got to know that Bruce went in flight 36 and Diana went in flights 18, 24, 54.

-- Since the witness had told that the theif was leaving in the first flight next day I found out the first flight the next day and it turned out to be flight 36.
-- The one in which Bruce travelled in. HENCE BRUCE IS THE THEIF.
SELECT * FROM flights WHERE day = 29 AND month = 7 AND year = 2024 AND origin_airport_id = (SELECT id FROM airpo
rts WHERE city = 'Fiftyville');

-- From the above commmand we got to know that flight 36 went to airport_id 4

-- This command is to find the airport with airport id 4. It tuns out to be NEW YORK CITY
SELECT * FROM airports WHERE id = 4;

-- From the previous call log command we found that the person bruce was talking to has phone number (676) 555-6554. Hence we find out his details in this command
SELECT * FROM PEOPLE WHERE phone_number = '(375) 555-8161';

-- The ACCOMPLIANCE of Bruce is therefore Robin

--  INVESTIGATION SUCCESSFUL

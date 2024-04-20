-- Gives a list of people who have directed a movie that recieved a rating of at least 9.0
SELECT name
    FROM people
    WHERE people.id IN (
        SELECT person_id
        FROM directors
        WHERE movie_id IN (
            SELECT ratings.movie_id
            FROM ratings
            WHERE rating >= 9.0));

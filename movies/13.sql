-- Gives the list of people who starred in a movie in which Kevin Bacon also starred.
SELECT name
    FROM movies
    JOIN stars ON movies.id = stars.movie_id
    JOIN people ON person_id = people.id
    WHERE movies.id IN (
        SELECT movie_id
        FROM stars
        WHERE person_id IN (
            SELECT people.id
            FROM people
            WHERE name = 'Kevin Bacon'
            AND birth = 1958))
    AND people.name != 'Kevin Bacon';

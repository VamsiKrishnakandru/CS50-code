-- Gives the list of titles of all movies in which both Bradley Cooper and Jennifer Lawrence starred.
SELECT title
    FROM movies
    WHERE movies.id IN (
        SELECT movie_id
        FROM stars
        WHERE person_id IN (
            SELECT people.id
            FROM people
            WHERE name = 'Bradley Cooper'))
    AND movies.id IN (
        SELECT movie_id
        FROM stars
        WHERE person_id IN (
            SELECT people.id
            FROM people
            WHERE name = 'Jennifer Lawrence'));

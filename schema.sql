CREATE EXTENSION IF NOT EXISTS postgis;

CREATE TABLE IF NOT EXISTS photos (
    id SERIAL PRIMARY KEY,
    title TEXT NOT NULL,
    location GEOGRAPHY(Point, 4326) NOT NULL
);

CREATE INDEX IF NOT EXISTS photos_location_gist_idx
    ON photos
    USING GIST (location);

INSERT INTO photos (title, location)
VALUES
    ('Wawel Castle', ST_SetSRID(ST_MakePoint(19.9366, 50.0541), 4326)::geography),
    ('Main Square', ST_SetSRID(ST_MakePoint(19.9403, 50.0617), 4326)::geography),
    ('Kazimierz', ST_SetSRID(ST_MakePoint(19.9445, 50.0488), 4326)::geography);
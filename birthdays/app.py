import os

from cs50 import SQL
from flask import Flask, flash, jsonify, redirect, render_template, request, session

# Configure application
app = Flask(__name__)

# Ensure templates are auto-reloaded
app.config["TEMPLATES_AUTO_RELOAD"] = True

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///birthdays.db")

# Vairable to validate date and month
DAY = list(range(1, 32, 1))
MONTH = list(range(1, 13, 1))
YEAR = list(range(1970, 2021, 1))


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/", methods=["GET", "POST"])
def index():
    if request.method == "POST":

        # Adding the user's entry into the database
        # converting the user input to int variable and catching if there is an error converting it
        name = request.form.get("name")
        try:
            day = int(request.form.get("day"))
            month = int(request.form.get("month"))
            year = int(request.form.get("year"))
        except ValueError:
            return redirect("/")

        if day not in DAY or month not in MONTH or year not in YEAR:
            return redirect("/")
        if name:
            db.execute(
                "INSERT INTO birthdays (name, month, day, year) VALUES (?, ?, ?, ?)", name, month, day, year)

        return redirect("/")

    else:

        # Displaying the entries in the database on index.html
        birthdays = db.execute("SELECT * FROM birthdays")

        return render_template("index.html", birthdays=birthdays)


@app.route("/delete", methods=["POST"])
def delete():
    id = request.form.get("id")
    if id:
        db.execute("DELETE FROM birthdays WHERE id = ?", id)
    return redirect("/")

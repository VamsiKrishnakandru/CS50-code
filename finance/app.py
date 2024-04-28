import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    portfolio = db.execute(
        "SELECT id, symbol, SUM(shares) FROM trades WHERE id = ? GROUP BY symbol HAVING SUM(shares) > 0 ORDER BY price DESC", session["user_id"])

    user = db.execute("SELECT * FROM users WHERE id = ?", session["user_id"])
    totalStock = 0
    for stock in portfolio:
        stock_data = lookup(stock["symbol"])
        stock["currentprice"] = stock_data["price"]
        stock["totalprice"] = stock_data["price"] * stock["SUM(shares)"]
        totalStock += stock["totalprice"]

    return render_template("index.html", portfolio=portfolio, user=user, totalStock=totalStock)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        user = db.execute("SELECT * FROM users WHERE id = ?", session["user_id"])
        quotedata = lookup(request.form.get("symbol"))

        if quotedata == None:
            return apology("invalid symbol", 400)

        shares = request.form.get("shares")
        if not shares:
            return apology("invalid shares", 400)
        try:
            share = int(shares)
        except ValueError:
            return apology("invalid shares", 400)
        if share < 1:
            return apology("invalid shares", 400)

        if user[0]["cash"] < (share * quotedata["price"]):
            return apology("can't afford", 400)

        db.execute("INSERT INTO trades (id, symbol, shares, price) VALUES(?, ?, ?, ?)",
                   session["user_id"], quotedata['symbol'], share, quotedata['price'])
        db.execute("UPDATE users SET cash = ? WHERE id = ?",
                   (user[0]["cash"] - share * quotedata["price"]), session["user_id"])
        flash('Bought!')

        return redirect("/")

    return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    portfolio = db.execute(
        "SELECT id, symbol, shares, price, transacted  FROM trades WHERE id = ? ORDER BY transacted", session["user_id"])

    return render_template("history.html", portfolio=portfolio)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        if not request.form.get("symbol"):
            return apology("empty symbol", 400)

        quotedata = lookup(request.form.get("symbol"))

        if quotedata == None:
            return apology("invalid symbol", 400)

        return render_template("quoted.html", quotedata=quotedata)

    return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":
        rows = db.execute("SELECT username FROM users")
        if not request.form.get("username"):
            return apology("username is blank", 400)
        for row in rows:
            if request.form.get("username") == row["username"]:
                return apology("username already exists", 400)
        if not request.form.get("password"):
            return apology("password is blank", 400)
        if request.form.get("password") != request.form.get("confirmation"):
            return apology("passwords don't match", 400)

        key = db.execute("INSERT INTO users (username, hash) VALUES (?, ?)", request.form.get(
            "username"), generate_password_hash(request.form.get("password"), method='pbkdf2', salt_length=16))

        return redirect("/")

    return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    if request.method == "POST":
        quotedata = lookup(request.form.get("symbol"))

        if quotedata == None:
            return apology("invalid symbol", 400)

        shares = request.form.get("shares")
        if not shares:
            return apology("invalid shares", 400)
        try:
            share = int(shares)
        except ValueError:
            return apology("invalid shares", 400)
        if share < 1:
            return apology("invalid shares", 400)
        if quotedata == None:
            return apology("invalid symbol", 400)
        portfolio = db.execute(
            "SELECT id, symbol, SUM(shares) FROM trades WHERE id = ? AND symbol = ? GROUP BY symbol HAVING SUM(shares)>0 ", session["user_id"], quotedata['symbol'])
        user = db.execute("SELECT * FROM users WHERE id = ?", session["user_id"])
        if not portfolio:
            return apology("symbol not owned", 400)
        if portfolio[0]["SUM(shares)"] < share:
            return apology("TOO MANY SHARES", 400)
        db.execute("UPDATE users SET cash = ? WHERE id = ?",
                   (user[0]["cash"] + quotedata['price'] * share), session["user_id"])
        db.execute("INSERT INTO trades (id, symbol, shares, price) VALUES(?, ?, ?, ?)",
                   session["user_id"], quotedata['symbol'], -share, quotedata['price'])
        flash('Sold!')
        return redirect("/")

    portfolio = db.execute(
        "SELECT id, symbol, SUM(shares) FROM trades WHERE id = ? GROUP BY symbol HAVING SUM(shares)>0 ORDER BY symbol", session["user_id"])

    return render_template("sell.html", portfolio=portfolio)


@app.route("/settings")
@login_required
def settings():
    """Show settings"""
    # Query database
    username = db.execute("SELECT username FROM users WHERE id = ?", session["user_id"])
    return render_template("settings.html", username=username[0]['username'])


@app.route("/updatepassword", methods=["GET", "POST"])
@login_required
def updatepassword():
    """Show settings"""
    if request.method == "POST":

        currentpassword = request.form.get("currentpassword")
        newpassword = request.form.get("newpassword")
        confirmation = request.form.get("confirmation")
        rows = db.execute("SELECT * FROM users WHERE id = ?", session["user_id"])
        if not (newpassword == confirmation):
            return apology("the passwords do not match", 400)
        if currentpassword == "" or newpassword == "" or confirmation == "":
            return apology("input is blank", 400)
        if not check_password_hash(rows[0]["hash"], currentpassword):
            return apology("invalid password", 403)
        hashcode = generate_password_hash(newpassword, method='pbkdf2:sha256', salt_length=8)
        db.execute("UPDATE users SET hash = ? WHERE id = ?", hashcode, session["user_id"])
        return redirect("/settings")

    else:
        return render_template("updatepassword.html")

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
    stocks = db.execute("SELECT symbol, shares FROM portfolio WHERE id=?", session["user_id"])

    total_value = 0
    for stock in stocks:
        quote = lookup(stock["symbol"])
        stock["price"] = quote["price"]
        stock["name"] = quote["name"]
        stock["total"] = stock["price"] * stock["shares"]
        total_value += stock["total"]

    user = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])
    cash = user[0]["cash"]

    grand_total = total_value + cash

    return render_template("index.html", stocks=stocks, cash=cash, total=grand_total)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":

        symbol = request.form.get("symbol").upper()
        if not symbol:
            return apology("Please enter symbol", 400)

        stock = lookup(symbol)
        if stock is None:
            return apology("Stock does not exist", 400)

        shares = request.form.get("shares")
        if not shares or not shares.isdigit() or int(shares) <= 0:
            return apology("please enter a number >0", 400)

        user = db.execute("SELECT cash FROM users WHERE id=?", session["user_id"])
        cur_cash = user[0]["cash"]

        total_cost = int(shares)*int(stock["price"])

        if cur_cash < total_cost:
            return apology("You dont have enough money", 400)

        db.execute("UPDATE users SET cash=cash - ? WHERE id=?", total_cost, session["user_id"])

        db.execute("INSERT INTO portfolio(id, symbol, shares) VALUES(?,?,?) ON CONFLICT(id, symbol) DO UPDATE SET shares = shares + ?", session["user_id"], symbol, shares, shares)
        db.execute("INSERT INTO history(user_id, symbol, shares, price, transacted, action) VALUES (?,?,?,?, CURRENT_TIMESTAMP, 'buy')", session["user_id"], symbol, shares, stock["price"])

        return redirect("/")

    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    history = db.execute("SELECT symbol,shares,price,transacted,action FROM history WHERE user_id=?", session["user_id"])
    return render_template("history.html", history=history)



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
        symbol = request.form.get("symbol")

        stock = lookup(symbol)
        if not stock:
            return apology("Stock not found", 400)

        return render_template("quoted.html", stock=stock)

    else:
        return render_template("quote.html")

@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""

    if request.method == "POST":

        username = request.form.get("username")
        if not username:
            return apology("Please enter username", 400)

        password = request.form.get("password")
        hashed = generate_password_hash(password, method='scrypt', salt_length=16)
        if not password:
            return apology("Please enter password", 400)
        try:
            db.execute("INSERT INTO users (username, hash) VALUES (?,?)",username, hashed)
        except ValueError:
            return apology("username exists", 400)

        confirmation = request.form.get("confirmation")
        if password != confirmation:
            return apology("password does not match confirmation", 400)

        return redirect("/login")

    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")
        shares = int(shares)

        if (not symbol):
            return apology("pls choose the symbol", 400)
        if not shares or int(shares) <= 0:
            return apology("Please enter a positive number of shares", 400)

        rows = db.execute("SELECT * FROM portfolio WHERE symbol=?", symbol)

        if len(rows) == 0:
            return apology("You dont own any of that stock", 400)

        shares_available = db.execute("SELECT shares FROM portfolio WHERE id=? AND symbol=?", session["user_id"], symbol)
        shares_available = shares_available[0]["shares"]
        if shares_available<shares:
            return apology("You dont have that many shares", 400)

        #for selling
        stock = lookup(symbol)
        sale_value = stock["price"]*shares

        #updating cash of user
        db.execute("UPDATE users SET cash=cash+? WHERE id=?", sale_value, session["user_id"])

        if shares == shares_available:
            db.execute("DELETE FROM portfolio WHERE id=? AND symbol=?", session["user_id"], symbol)
        else:
            db.execute("UPDATE portfolio SET shares=shares - ? WHERE id=? AND symbol=?", shares, session["user_id"], symbol)

        #history
        db.execute("INSERT INTO history(user_id, symbol, shares, price, transacted, action) VALUES(?, ?, ?, ?, CURRENT_TIMESTAMP,'sell')", session["user_id"], symbol, shares, stock["price"])

        return redirect("/")

    else:
        stocks = db.execute("SELECT symbol FROM portfolio WHERE id=?", session["user_id"])

        return render_template("sell.html", stocks=stocks)

@app.route("/addcash", methods=["GET", "POST"])
@login_required
def addcash():

    if request.method == "POST":
        toadd = request.form.get("cash")
        float(toadd)
        try:
            db.execute("UPDATE users SET cash = cash+? WHERE id=?", toadd, session["user_id"])
        except:
            return apology("transaction not successful", 400)

        return redirect("/")

    else:
        return render_template("addcash.html")

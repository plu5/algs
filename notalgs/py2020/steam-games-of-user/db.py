import sqlite3

def db_connect(db_path):
    con = sqlite3.connect(db_path)
    return con

def init_tables(db_path):
    con = db_connect(db_path)
    cur = con.cursor()
    cur.execute("""
    CREATE TABLE IF NOT EXISTS games (id integer PRIMARY KEY, name text NOT NULL UNIQUE, date text NOT NULL)""")
    return (con, cur)

def add_game(con, name, date):
    sql = """
    INSERT or IGNORE INTO games (name, date)
    VALUES (?, ?)"""
    cur = con.cursor()
    cur.execute(sql, (name, date))
    return cur.lastrowid

def get_game(con, lid):
    sql = """
    select name from games where id is ?"""
    cur = con.cursor()
    cur.execute(sql, [lid])
    return cur.fetchone()

def get_last_id(con):
    sql = """SELECT max(id) from games"""
    cur = con.cursor()
    cur.execute(sql)
    return cur.fetchone()

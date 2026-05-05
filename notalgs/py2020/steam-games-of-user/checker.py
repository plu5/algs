from contextlib import closing
from datetime import datetime
from requests import get
from requests.exceptions import RequestException
import json
import db
import os

def simple_get(url):
    """
    Attempts to get the content at `url` by making an HTTP GET request.
    If the content-type of response is some kind of HTML/XML, return the
    text content, otherwise return None
    """
    try:
        with closing(get(url, stream=True)) as resp:
            if is_good_response(resp):
                return resp.content
            else:
                return None

    except RequestException as e:
        log_error('Error during requests to {0} : {1}'.format(url, str(e)))
        return None


def is_good_response(resp):
    """
    Returns true if the response seems to be HTML, false otherwise
    """
    content_type = resp.headers['Content-Type'].lower()
    return (resp.status_code == 200
            and content_type is not None
            and content_type.find('html') > -1)


def log_error(e):
    """
    It is always a good idea to log errors.
    This function just prints them, but you can
    make it do anything.
    """
    print(e)


def get_games(steam_id, con):
    """
    Downloads the page with list of games of user and returns ...
    """
    url = "https://steamcommunity.com/id/{}/games/?tab=all".format(steam_id)
    response = simple_get(url)
    #print(response)
    # with open('test.txt', 'w') as tfile:
    #     print(response, file=tfile)

    # if response is not None:
    #     html = BeautifulSoup(response, 'html.parser')
    #     games_list_rows = html.select_one("#games_list_rows")
    #     print(games_list_rows)
    #     if games_list_rows:
    #         for game_div in games_list_rows.children:
    #             print(game_div)
    #             # print(game_div.select_one(".gameListRowItemName"))
    #             # print(game_div.select_one(".hours_played"))
    response = response.decode('UTF-8', 'replace')
    rgGames = response.split("rgGames = ", 1)[-1].split('];', 1)[0] + "]"
    # with open('test.txt', 'w', encoding='utf8') as tfile:
    #     print(rgGames, file=tfile)
    rgGames = json.loads(rgGames)
    date = datetime.now().isoformat()
    for game in rgGames:
        name = game["name"]
        game_id = db.add_game(con, name, date)
        con.commit()

    
def main():
    steam_id = input("Enter user’s Steam ID (non-numerical): ")
    db_path = os.path.join(os.path.dirname(__file__), '{}_games.db'.format(steam_id))
    con, cur = db.init_tables(db_path)
    get_games(steam_id, con)

if __name__ == "__main__":
    main()

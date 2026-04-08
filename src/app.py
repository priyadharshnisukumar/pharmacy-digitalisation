from flask import Flask, request, render_template
import subprocess

app = Flask(__name__, template_folder="../frontend")


@app.route('/')
def home():
    return render_template("dashboard.html")


@app.route('/add-page')
def add_page():
    return render_template("add_medicines.html")


@app.route('/add', methods=['POST'])
def add_medicine():
    id = request.form['id']
    name = request.form['name']
    quantity = request.form['quantity']
    expiry = request.form['expiry']
    bin_loc = request.form['bin']
    price = request.form['price']

    # Fix spaces issue
    name = name.replace(" ", "_")

    result = subprocess.run(
        ["./inventory", "add", id, name, quantity, expiry, bin_loc, price],
        capture_output=True,
        text=True
    )

    return result.stdout

@app.route('/view')
def view_medicines():
    medicines = []

    try:
        with open("medicines.txt", "r") as f:
            for line in f:
                parts = line.strip().split()

                med = {
                    "id": parts[0],
                    "name": parts[1].replace("_", " "),
                    "quantity": parts[2],
                    "expiry": parts[3],
                    "bin": parts[4],
                    "price": parts[5]
                }

                medicines.append(med)
    except:
        medicines = []

    return render_template("view_medicines.html", medicines=medicines)

if __name__ == "__main__":
    app.run(debug=True)
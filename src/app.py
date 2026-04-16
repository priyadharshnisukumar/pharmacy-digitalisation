from flask import Flask, request, render_template, send_file
import subprocess
from reportlab.platypus import SimpleDocTemplate, Paragraph
from reportlab.lib.styles import getSampleStyleSheet
import json

app = Flask(__name__, template_folder="../frontend")


# ================= HOME =================
@app.route('/')
def home():
    return render_template("dashboard.html")


# ================= ADD =================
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

    name = name.replace(" ", "_")

    result = subprocess.run(
        ["./inventory", "add", id, name, quantity, expiry, bin_loc, price],
        capture_output=True,
        text=True
    )

    return result.stdout


# ================= VIEW =================
@app.route('/view')
def view_medicines():
    medicines = []

    try:
        with open("medicines.txt", "r") as f:
            for line in f:
                parts = line.strip().split()

                if len(parts) == 6:
                    medicines.append({
                        "id": parts[0],
                        "name": parts[1].replace("_", " "),
                        "quantity": parts[2],
                        "expiry": parts[3],
                        "bin": parts[4],
                        "price": parts[5]
                    })
    except:
        medicines = []

    return render_template("view_medicines.html", medicines=medicines)


# ================= UPDATE =================
@app.route('/update-page')
def update_page():
    medicines = []

    try:
        with open("medicines.txt", "r") as f:
            for line in f:
                parts = line.strip().split()

                if len(parts) >= 2:
                    medicines.append({
                        "id": parts[0],
                        "name": parts[1].replace("_", " ")
                    })
    except:
        medicines = []

    return render_template("update_stock.html", medicines=medicines)


@app.route('/update', methods=['POST'])
def update_stock():
    id = request.form['id']
    quantity = request.form['quantity']

    result = subprocess.run(
        ["./inventory", "update", id, quantity],
        capture_output=True,
        text=True
    )

    return result.stdout


# ================= GENERATE INVOICE (MAIN) =================

@app.route('/gen-invoice')
def gen_invoice_page():
    return render_template("gen_invoice.html")

@app.route('/generate-invoice', methods=['POST'])
def generate_invoice():

    patient = request.form['patient']
    doctor  = request.form['doctor']
    date    = request.form['date']

    # Get cart from frontend
    cart = json.loads(request.form['cart'])

    # Send cart to C
    for item in cart:
        subprocess.run(
            ["./inventory", "addcart", str(item['id']), str(item['qty'])],
            capture_output=True,
            text=True
        )

    # Generate invoice using C
    subprocess.run(
        ["./inventory", "invoice", patient, doctor, date],
        capture_output=True,
        text=True
    )

    # Convert invoice.txt → PDF
    pdf_path = "invoice.pdf"

    doc = SimpleDocTemplate(pdf_path)
    styles = getSampleStyleSheet()

    elements = []

    try:
        with open("invoice.txt", "r") as f:
            for line in f:
                elements.append(Paragraph(line.strip(), styles["Normal"]))
    except:
        elements.append(Paragraph("No invoice data found", styles["Normal"]))

    doc.build(elements)

    return send_file(pdf_path, as_attachment=True)


# ================= SEARCH =================
@app.route('/search')
def search():
    name = request.args.get('name').replace(" ", "_")

    result = subprocess.run(
        ["./inventory", "search", name],
        capture_output=True,
        text=True
    )

    return result.stdout


# ================= ADD CART =================
@app.route('/addcart')
def add_cart():
    id = request.args.get('id')
    qty = request.args.get('qty')

    result = subprocess.run(
        ["./inventory", "addcart", id, qty],
        capture_output=True,
        text=True
    )

    return result.stdout


# ================= DIRECT INVOICE (OPTIONAL) =================
@app.route('/invoice')
def invoice():
    patient = request.args.get('patient').replace(" ", "_")
    doctor = request.args.get('doctor').replace(" ", "_")
    date = request.args.get('date')

    result = subprocess.run(
        ["./inventory", "invoice", patient, doctor, date],
        capture_output=True,
        text=True
    )

    return result.stdout


# ================= RUN =================
if __name__ == "__main__":
    app.run(debug=True)
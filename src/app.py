import os
from flask import Flask, request, render_template, send_file
from datetime import datetime, timedelta
import subprocess
from reportlab.platypus import SimpleDocTemplate, Paragraph
from reportlab.lib.styles import getSampleStyleSheet
import json

app = Flask(__name__, template_folder="../frontend")


#=============dashboard=============
@app.route('/dashboard')
def dashboard():
    return render_template("dashboard.html")

# ================= HOME =================
@app.route('/')
def home():
    return render_template("login.html")

#==============SIGN UP================
@app.route('/signup-page')
def signup_page():
    return render_template("signup.html")

@app.route('/signup', methods=['POST'])
def signup():
    username = request.form['username']
    password = request.form['password']

    with open("users.txt", "a") as f:
        f.write(f"{username},{password}\n")

    return render_template("login.html", message="Account created! Please login.")
#============LOGIN=================
from flask import redirect, url_for

@app.route('/login', methods=['POST'])
def login():
    username = request.form['username']
    password = request.form['password']

    if not os.path.exists("users.txt"):
        return "fail"

    with open("users.txt", "r") as f:
        for line in f:
            parts = line.strip().split(",")

            if len(parts) != 2:
                continue

            stored_user, stored_pass = parts

            if username.strip() == stored_user.strip() and password.strip() == stored_pass.strip():
                return "success"

    return "fail"

# ================= DOWNLOAD REPORT PAGE =================
@app.route('/download-reports')
def download_reports_page():
    return render_template("download_rep.html")


# ================= ADD =================
@app.route('/add-page')
def add_page():
    return render_template("add_medicines.html")

# ================= GENERATE INVOICE PAGE =================
@app.route('/gen-invoice')
def gen_invoice_page():
    return render_template("gen_invoice.html")

#===============CHECK ALERTS==============
@app.route('/check-alerts')
def check_alerts_page():
    return render_template("check_alerts.html")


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


@app.route('/generate-invoice', methods=['POST'])
def generate_invoice():

    patient = request.form['patient']
    doctor  = request.form['doctor']
    date    = request.form['date']

    # 🔥 Directly call C (cart already stored)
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

#==========DAILY REPORTS==================

@app.route('/download/daily')
def download_daily():

    today = datetime.now().strftime("%Y-%m-%d")
    total = 0

    try:
        with open("sales.txt") as f:
            for line in f:
                date, amount = line.strip().split()
                if date == today:
                    total += float(amount)
    except:
        pass

    pdf_path = "daily_report.pdf"

    doc = SimpleDocTemplate(pdf_path)
    styles = getSampleStyleSheet()

    elements = []
    elements.append(Paragraph(f"Daily Sales Report - {today}", styles["Title"]))
    elements.append(Paragraph(f"Total Sales: ₹{total}", styles["Normal"]))

    doc.build(elements)

    return send_file(pdf_path, as_attachment=True)

#=================MONTHLY REPORT==============

from datetime import datetime

@app.route('/download/monthly')
def download_monthly():

    today = datetime.now()
    total = 0

    try:
        with open("sales.txt") as f:
            for line in f:
                date_str, amount = line.strip().split()
                date = datetime.strptime(date_str, "%Y-%m-%d")

                # ✅ FIXED CONDITION
                if date.year == today.year and date.month == today.month:
                    total += float(amount)

    except:
        pass

    pdf_path = "monthly_report.pdf"

    from reportlab.platypus import SimpleDocTemplate, Paragraph
    from reportlab.lib.styles import getSampleStyleSheet

    doc = SimpleDocTemplate(pdf_path)
    styles = getSampleStyleSheet()

    elements = []
    elements.append(Paragraph("Monthly Sales Report", styles["Title"]))
    elements.append(Paragraph(f"Total Sales: ₹{total}", styles["Normal"]))

    doc.build(elements)

    return send_file(pdf_path, as_attachment=True)

#=============WEEKLY REPORT===================

@app.route('/download/weekly')
def download_weekly():

    today = datetime.now()
    week_ago = today - timedelta(days=7)

    total = 0

    try:
        with open("sales.txt") as f:
            for line in f:
                date_str, amount = line.strip().split()
                date = datetime.strptime(date_str, "%Y-%m-%d")

                if date >= week_ago:
                    total += float(amount)
    except:
        pass

    pdf_path = "weekly_report.pdf"

    doc = SimpleDocTemplate(pdf_path)
    styles = getSampleStyleSheet()

    elements = []
    elements.append(Paragraph("Weekly Sales Report", styles["Title"]))
    elements.append(Paragraph(f"Total Sales: ₹{total}", styles["Normal"]))

    doc.build(elements)

    return send_file(pdf_path, as_attachment=True)

# ================= ADD CART =================
@app.route('/addcart')
def add_cart():
    id = request.args.get('id')
    qty = request.args.get('qty')

    subprocess.run(
        ["./inventory", "addcart", id, qty],
        capture_output=True,
        text=True
    )

    return "OK"

#===================clear-cart=============

@app.route('/clearcart')
def clear_cart():
    open("cart.txt", "w").close()
    return "Cart cleared"

@app.route('/getcart')
def get_cart():
    items = []

    try:
        with open("cart.txt", "r") as f:
            for line in f:
                parts = line.strip().split()
                if len(parts) == 5:
                    items.append({
                        "id": parts[0],
                        "name": parts[1],
                        "bin": parts[2],
                        "price": float(parts[3]),
                        "qty": int(parts[4])
                    })
    except:
        pass

    return {"cart": items}

#==========check-alerts==================

@app.route('/alerts')
def alerts():
    result = subprocess.run(
        ["./inventory", "alerts"],
        capture_output=True,
        text=True
    )

    try:
        data = json.loads(result.stdout)
    except:
        data = {"expiry": [], "lowstock": []}

    return data

# ================= RUN =================
if __name__ == "__main__":
    app.run(debug=True)
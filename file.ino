#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>

const byte DNS_PORT = 53;
IPAddress apIP(192, 168, 4, 1);
DNSServer dnsServer;
ESP8266WebServer server(80);

const char* apSSID = "EST";
const char* apPassword = "";

struct UserData {
  String fullName;
  String phoneNumber;
  String selectedPlan;
  float planPrice;
  unsigned long startTime;
  unsigned long duration; // in milliseconds
  bool active;
};

const int MAX_USERS = 50;
UserData userList[MAX_USERS];
int userCount = 0;

// Plan definitions
struct Plan {
  String name;
  float price;
  unsigned long duration; // in milliseconds
};

Plan plans[] = {
  {"1 hour", 0.3, 3600000},       // 1 hour
  {"3 hours", 0.8, 10800000},     // 3 hours
  {"6 hours", 1.6, 21600000},     // 6 hours
  {"1 day", 6.0, 86400000}        // 1 day
};
const int planCount = 4;

String formatTime(unsigned long millis) {
  unsigned long seconds = millis / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  unsigned long days = hours / 24;
  
  seconds %= 60;
  minutes %= 60;
  hours %= 24;
  
  char buf[30];
  if (days > 0) {
    snprintf(buf, sizeof(buf), "%lud %02lu:%02lu:%02lu", days, hours, minutes, seconds);
  } else {
    snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu", hours, minutes, seconds);
  }
  return String(buf);
}

void handleRoot() {
  // Show plan selection page
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>EST Wi-Fi Plan Selection</title>
  <style>
    :root {
      --primary: #4361ee;
      --secondary: #3f37c9;
      --success: #4cc9f0;
      --danger: #f72585;
      --dark: #212529;
      --light: #f8f9fa;
    }
    
    * { box-sizing: border-box; margin:0; padding:0; }
    body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: linear-gradient(135deg, #f5f7fa 0%, #c3cfe2 100%); min-height:100vh; padding:20px; color: var(--dark); }
    .container { max-width:500px; margin:0 auto; }
    .card { background:white; border-radius:15px; box-shadow:0 10px 30px rgba(0,0,0,0.1); overflow:hidden; margin-bottom:30px; }
    .card-header { background: linear-gradient(to right, var(--primary), var(--secondary)); color:white; padding:20px; text-align:center; }
    .card-header h1 { font-size:24px; font-weight:600; }
    .card-body { padding:25px; }
    .plan-option { display:block; width:100%; padding:15px; margin-bottom:10px; background:white; border:2px solid #ddd; border-radius:8px; text-align:center; cursor:pointer; transition:all 0.3s; }
    .plan-option:hover { border-color:var(--primary); transform:translateY(-2px); box-shadow:0 5px 15px rgba(0,0,0,0.1); }
    .plan-option.selected { border-color: var(--primary); background-color: rgba(67,97,238,0.1); }
    .plan-name { font-size:18px; font-weight:600; margin-bottom:5px; }
    .plan-price { font-size:22px; font-weight:700; color: var(--primary); }
    .btn { display:inline-block; background: linear-gradient(to right, var(--primary), var(--secondary)); color:white; border:none; border-radius:8px; padding:12px 20px; font-size:16px; font-weight:500; cursor:pointer; text-align:center; width:100%; transition:all 0.3s; margin-top:10px; }
    .btn:hover { transform:translateY(-2px); box-shadow:0 5px 15px rgba(0,0,0,0.1); }
    .btn:disabled { background:#ddd; cursor:not-allowed; transform:none; box-shadow:none; }
    .payment-card { background:white; border-radius:15px; box-shadow:0 10px 30px rgba(0,0,0,0.1); padding:20px; margin-bottom:20px; border:2px solid var(--danger); }
    .payment-card h2 { font-size:20px; margin-bottom:15px; color:var(--danger); text-align:center; }
    .payment-details { background:#fff5f7; border-radius:10px; padding:15px; margin-top:10px; }
    .payment-details p { margin-bottom:10px; font-size:16px; }
    .payment-details strong { color: var(--danger); }
    .highlight-box { background:#fff5f7; border-left:4px solid var(--danger); padding:15px; margin:15px 0; border-radius:0 8px 8px 0; }
  </style>
</head>
<body>
  <div class="container">
    <div class="card">
      <div class="card-header">
        <h1>EST Wi-Fi Plan Selection</h1>
      </div>
      <div class="card-body">
        <form id="planForm" action="/select-plan" method="POST">
          <input type="hidden" id="selectedPlan" name="selectedPlan" value="">
)rawliteral";

  // Add plan options
  for (int i = 0; i < planCount; i++) {
    html += "<div class=\"plan-option\" onclick=\"selectPlan('" + plans[i].name + "', " + String(plans[i].price) + ", " + String(plans[i].duration) + ")\">";
    html += "<div class=\"plan-name\">" + plans[i].name + "</div>";
    html += "<div class=\"plan-price\">" + String(plans[i].price) + " ₼</div>";
    html += "</div>";
  }

  html += R"rawliteral(
          <button type="submit" id="submitBtn" class="btn" disabled>Continue</button>
        </form>
      </div>
    </div>
    
    <div class="payment-card">
      <h2>PAYMENT INFORMATION</h2>
      <div class="payment-details">
        <p><strong>Card Number:</strong></p>
        <div class="highlight-box">
          <p style="font-size:18px; font-weight:bold; text-align:center; margin:0;">4169 7388 4648 4370</p>
        </div>
        <p style="text-align:center; margin-top:10px;">Transfer money to this card to connect to Wi-Fi.</p>
      </div>
    </div>
  </div>
  
  <script>
    function selectPlan(planName, planPrice, planDuration) {
      document.getElementById('selectedPlan').value = planName + '|' + planPrice + '|' + planDuration;
      document.getElementById('submitBtn').disabled = false;
      
      const options = document.querySelectorAll('.plan-option');
      options.forEach(option => {
        option.classList.remove('selected');
        if(option.querySelector('.plan-name').textContent === planName) {
          option.classList.add('selected');
        }
      });
    }

    document.getElementById('planForm').addEventListener('submit', function(e) {
      e.preventDefault();
      const submitBtn = document.getElementById('submitBtn');
      submitBtn.disabled = true;
      submitBtn.textContent = 'Redirecting...';
      this.submit();
    });
  </script>
</body>
</html>
  )rawliteral";

  server.send(200, "text/html", html);
}

// Similarly, translate all other pages like handlePlanSelection(), handleSubmit(), handleInfo() with English labels, titles, button texts, and instructions.

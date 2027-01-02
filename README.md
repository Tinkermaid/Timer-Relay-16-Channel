**New board?** Download [FirstInstall.bin](https://github.com/Tinkermaid/Timer-Relay-16-Channel/releases/tag/FirstInstall)

<main>
<div id="pg-quickstart" style="display: none;">
<div id="quickstart" style="background:linear-gradient(135deg,#1565C0,#42A5F5);color:#fff;border-radius:12px;padding:26px 22px;margin-bottom:16px">
<h1 style="font-size:26px;margin:0 0 10px">Meet your magic switchboard</h1>
<p style="font-size:15px;line-height:1.6;margin:0">Imagine a helper that never forgets. Your switchboard can switch on your fairy lights when it gets dark, water your plants while you are still asleep, or keep a cosy corner warm for your pet. <strong>You tell your switchboard what to do, and you don’t need to know any programming.</strong></p>
</div>

<div class="help-grid">

<div class="card help-card">
<span class="tag">Chapter 1</span>
<h2>Give your switchboard hands</h2>
<p>Your switchboard is the brain, and <strong>relays</strong> are its hands. A relay is a switch that the brain can flip by itself. You can have up to 16.</p>
<ul>
<li><strong>Plug in the hands.</strong> A little cable with four wires connects your switchboard to the relay board.</li>
<li><strong>Wake your switchboard up.</strong> Plug in a USB cable, like charging a phone.</li>
<li><strong>Name your relays.</strong> Give them names like “Fairy light”, “Plant shower” or “Steam engine”.</li>
<li><strong>Choose the moment.</strong> Pick a time to start and a time to stop, choose the days and months, and press <strong>Save</strong>. That’s it! Each relay can have up to 8 timers.</li>
</ul>
</div>

<div class="card help-card">
<span class="tag">Chapter 2</span>
<h2>Let’s get connected</h2>
<p>Your switchboard can make its <strong>own WiFi</strong>, a tiny private network just for saying hello.</p>
<ul>
<li><strong>Find your switchboard.</strong> Open the WiFi list on your phone and tap your switchboard’s name.</li>
<li><strong>Open the front door.</strong> Type <strong>192.168.4.1</strong> into your web browser. This number works like a house number that leads you to your switchboard.</li>
<li><strong>Bring your switchboard home.</strong> On the <strong>WiFi</strong> page, choose your family’s WiFi and type the password. Then pick your time zone on the <strong>Time</strong> page.</li>
<li><strong>Give a permanent address.</strong> This is called a <strong>static IP</strong>. Your switchboard then keeps the same house number, so you can always find your way back.</li>
<li><strong>Add real buttons.</strong> A board for up to 16 push buttons stacks right on top. Press once to switch something, press again to go back to how things were set before.</li>
</ul>
</div>

<div class="card help-card">
<span class="tag">Chapter 3</span>
<h2>Give your switchboard senses</h2>
<p>You see, hear and feel. With up to 41 <strong>sensors</strong>, your switchboard can notice things too.</p>
<ul>
<li><strong>Notice things.</strong> Is the door open? Is the water tank full?</li>
<li><strong>Feel the world.</strong> Is it warm, damp or bright?</li>
<li><strong>Teach accuracy.</strong> If your switchboard says 21° but your good thermometer says 20°, you can correct the reading. This is called <strong>calibrating</strong>.</li>
<li><strong>Make clever rules.</strong> “Switch on the fan, but only if it is too warm.” Now your switchboard isn’t just following the clock. <strong>Your switchboard is making decisions with your rules.</strong></li>
</ul>
<p><em>And that is how inventors begin: with one little idea and a switch that obeys.</em></p>
</div>

</div>
</div>

<div id="pg-info" style="">
<style>
#pg-info .card{margin-bottom:14px}
#pg-info table{width:100%;border-collapse:collapse;font-size:13px}
#pg-info td,#pg-info th{border-bottom:1px solid #E3E8EF;padding:6px;text-align:left}
.dg{display:flex;flex-wrap:wrap;align-items:center;gap:6px;margin:12px 0}
.bx{border:2px solid #1565C0;border-radius:10px;background:#E3F2FD;color:#0D47A1;padding:10px;text-align:center;font-size:12px;line-height:1.5}
.bx b{display:block;font-size:14px}
.ln{font-size:13px;font-weight:700;color:#607D8B;text-align:center}
</style>

<div class="card help-card">
<h2>Meet the parts</h2>
<figure style="text-align:center;margin:12px 0"><img src="./Help2_files/lilygo.webp" alt="LilyGO T-Display-S3" style="max-width:100%;width:320px"><figcaption>LilyGO T-Display-S3 · about €15–25</figcaption></figure>
<p>The <strong>LilyGO</strong> is the brain of your switchboard. It is a small board with its own colour screen and WiFi. It remembers your timers, watches the clock, decides what to switch and serves the web pages you are reading now.</p>
<p>The brain has only a few pins, so it gets helpers. Each helper is an <strong>MCP23017</strong> board, called MCP for short, which adds 16 connections. <strong>MCP1</strong> listens to your push buttons, <strong>MCP2</strong> switches the relays and <strong>MCP3</strong> listens to simple ON/OFF sensors.</p>
<p>A <strong>relay</strong> is a switch that the brain can flip. A <strong>solid state relay (SSR)</strong> does this electronically, so it is silent and has no moving parts. It keeps the small brain side separate from the thing you switch.</p>
<p>The <strong>DS3231 real time clock</strong> is optional. It is a tiny clock with its own battery, so your switchboard still knows the time after a power cut, even without internet.</p>
<p><strong>Sensors</strong> are the senses of your switchboard. They report things such as temperature, light or whether a door is open.</p>
</div>

<div class="card help-card">
<h2>Addresses: every part has its own door number</h2>
<p>Several parts share the same two wires. This shared road is called <strong>I2C</strong>. Like houses in one street, each part needs its own number, called an address, so the brain knows whom it is speaking to. Two parts must never have the same number.</p>
<p>An MCP board has three small settings named A0, A1 and A2. A <strong>0</strong> means connected to GND and a <strong>1</strong> means connected to 3V. You make the connection with a small <strong>solder blob</strong> across the pads, or with a jumper. Boards look different, so follow the printing on yours, and always unplug power first.</p>
<div style="overflow-x:auto"><table>
<tbody><tr><th>Part</th><th>Job</th><th>Address</th><th>Setting A2 A1 A0</th></tr>
<tr><td>MCP1</td><td>Push buttons</td><td>0x20</td><td>0 0 0</td></tr>
<tr><td>MCP2</td><td>Relays</td><td>0x21</td><td>0 0 1</td></tr>
<tr><td>MCP3</td><td>Simple sensors</td><td>0x22</td><td>0 1 0</td></tr>
<tr><td>DS3231</td><td>Clock</td><td>0x68</td><td>Fixed</td></tr>
<tr><td>BME280</td><td>Climate</td><td>0x76 or 0x77</td><td>Set on its board</td></tr>
<tr><td>BH1750</td><td>Light</td><td>0x23</td><td>ADDR to GND</td></tr>
<tr><td>ADS1115 (up to 3)</td><td>Voltages</td><td>0x48, 0x49, 0x4A</td><td>ADDR to GND, 3V, SDA</td></tr>
</tbody></table></div>
</div>

<div class="card help-card">
<h2>Step 1: the brain, MCP2 and your first relay</h2>
<div style="display:flex;flex-wrap:wrap;gap:14px;justify-content:center;text-align:center">
<figure style="margin:0"><img src="./Help2_files/mcp23017.webp" alt="MCP23017 board" style="max-width:100%;width:260px"><figcaption>MCP23017 board · about €3–10</figcaption></figure>
<figure style="margin:0"><img src="./Help2_files/ssr4.webp" alt="4 channel solid state relay board" style="max-width:100%;width:248px"><figcaption>4 channel SSR board · about €8–25</figcaption></figure>
</div>
<p><strong>The 4 channel relay board</strong> carries four solid state relays. Each has two screw terminals for the thing you switch, and the small green terminals take the signals from MCP2. Boards of this type are usually powered with 5 to 12 V DC and switch 24 to 380 V <strong>AC only</strong>, so they are not for DC model railways. The sellers’ 8 A rating is a maximum, so stay well below it.</p>
<p><strong>High or low:</strong> small solder pads on the back choose whether a HIGH or a LOW signal switches a relay ON. They are usually set to LOW, so choose Active LOW on the <strong>GPIO</strong> page. MCP2 gives 3.3 V signals, so test that every relay also switches fully OFF. Check your seller’s data sheet for the input current.</p>
<div class="dg">
<div class="bx"><b>USB power</b>5 V supply</div><div class="ln">① →</div>
<div class="bx"><b>LilyGO</b>3V · GND<br>pin 1 · pin 2</div><div class="ln">②③④⑤ →</div>
<div class="bx"><b>MCP2 (0x21)</b>VCC · GND<br>SDA · SCL<br>A0</div><div class="ln">⑥⑦ →</div>
<div class="bx"><b>SSR 1</b>input +<br>input −</div>
</div>
<p><strong>① USB cable:</strong> brings 5 V power from a USB supply or computer to the LilyGO.</p>
<p><strong>② Power:</strong> LilyGO <strong>3V</strong> to MCP2 <strong>VCC</strong>. This feeds the helper board.</p>
<p><strong>③ Ground:</strong> LilyGO <strong>GND</strong> to MCP2 <strong>GND</strong>. This is the common return path.</p>
<p><strong>④ Data:</strong> LilyGO <strong>pin 1</strong> to MCP2 <strong>SDA</strong>. The messages travel here.</p>
<p><strong>⑤ Clock:</strong> LilyGO <strong>pin 2</strong> to MCP2 <strong>SCL</strong>. This sets the rhythm of the messages.</p>
<p><strong>⑥ Switch signal:</strong> MCP2 <strong>A0</strong> to the SSR <strong>input +</strong>. This tells relay 1 to switch.</p>
<p><strong>⑦ Signal return:</strong> SSR <strong>input −</strong> to <strong>GND</strong>.</p>
<p>Pins A0 to A7 are relays 1 to 8, and B0 to B7 are relays 9 to 16. Check that your SSR works with a 3.3 V signal. A ready made SSR board also needs its own supply. If a relay is ON when it should be OFF, change Active HIGH/LOW on the <strong>GPIO</strong> page. Use a DC SSR for DC things, such as a model railway, and an AC SSR for AC things.</p>
</div>

<div class="card help-card">
<h2>Step 2: add your push buttons</h2>
<div class="dg">
<div class="bx"><b>LilyGO</b>brain</div><div class="ln">②③④⑤ →</div>
<div class="bx"><b>MCP2 (0x21)</b>relays</div><div class="ln">⑧ →</div>
<div class="bx"><b>MCP1 (0x20)</b>A0<br>GND</div><div class="ln">⑨⑩ →</div>
<div class="bx"><b>Button 1</b>two contacts</div>
</div>
<p><strong>②③④⑤:</strong> the same four wires as in step 1.</p>
<p><strong>⑧ Stack:</strong> before stacking, set MCP1 to 0x20. Then stack it on MCP2, so VCC, GND, SDA and SCL are passed on. Unplug power while you do this.</p>
<p><strong>⑨ Button wire:</strong> one contact of the button to MCP1 <strong>A0</strong>.</p>
<p><strong>⑩ Return wire:</strong> the other contact to <strong>GND</strong>. No resistor is needed.</p>
<p>A0 to A7 are buttons 1 to 8, and B0 to B7 are buttons 9 to 16. Button 1 belongs to relay 1. Press once and the relay switches the other way. Press again and it returns to Auto or Manual, as set on the Relays page. A timer that starts or stops also ends button mode.</p>
</div>

<div class="card help-card">
<h2>Step 3: give your switchboard senses</h2>
<figure style="text-align:center;margin:12px 0"><img src="./Help2_files/bme280.webp" alt="BME280 sensor board" style="max-width:100%;width:220px"><figcaption>BME280 sensor board · about €5–12</figcaption></figure>
<div style="overflow-x:auto">
<div style="display:grid;grid-template-columns:repeat(5,max-content);gap:8px;align-items:center;margin:12px 0">
<div class="bx"><b>LilyGO</b>3V · GND<br>pin 1 · pin 2</div><div class="ln">⑪⑫⑬⑭ →</div>
<div class="bx"><b>MCP3 (0x22)</b>VCC · GND<br>SDA · SCL<br>A0 · GND</div><div class="ln">⑮⑯ →</div>
<div class="bx"><b>Door contact</b>two wires</div>
<div class="ln" style="grid-column:1">⑰⑱⑲⑳ ↓</div>
<div class="bx" style="grid-column:1"><b>BME280 (0x76)</b>VCC · GND<br>SDA · SCL</div>
</div>
</div>
<p><strong>⑪ Power:</strong> LilyGO <strong>3V</strong> to MCP3 <strong>VCC</strong>. This feeds the sensor helper.</p>
<p><strong>⑫ Ground:</strong> LilyGO <strong>GND</strong> to MCP3 <strong>GND</strong>. This is the common return path.</p>
<p><strong>⑬ Data:</strong> LilyGO <strong>pin 1</strong> to MCP3 <strong>SDA</strong>. MCP3 reports here what it senses.</p>
<p><strong>⑭ Clock:</strong> LilyGO <strong>pin 2</strong> to MCP3 <strong>SCL</strong>. This keeps both in step.</p>
<p><strong>⑮ Sensor wire:</strong> MCP3 <strong>A0</strong> to one side of the door contact.</p>
<p><strong>⑯ Return wire:</strong> the other side of the contact to MCP3 <strong>GND</strong>. Open reads HIGH, closed reads LOW.</p>
<p><strong>⑰ Power:</strong> LilyGO <strong>3V</strong> to BME280 <strong>VCC</strong>.</p>
<p><strong>⑱ Ground:</strong> LilyGO <strong>GND</strong> to BME280 <strong>GND</strong>.</p>
<p><strong>⑲ Data:</strong> LilyGO <strong>pin 1</strong> to BME280 <strong>SDA</strong>.</p>
<p><strong>⑳ Clock:</strong> LilyGO <strong>pin 2</strong> to BME280 <strong>SCL</strong>.</p>
<p>Wires ⑲ and ⑳ share pins 1 and 2 with the MCP boards. That is how I2C works: everyone uses the same road and answers to its own address. The BME280 measures temperature, humidity and air pressure. The similar looking BMP280 does not work with this software. Restart the switchboard after adding parts.</p>
<p><strong>Calibration</strong> means teaching a sensor to be accurate. On the <strong>Sensors</strong> page, press ⚙. “Raw” is what the sensor reports and “scaled” is what you see. If your switchboard shows 21° but a trusted thermometer shows 20°, keep raw low at −40 and raw high at 85, then set scaled low to −41 and scaled high to 84. Every reading is now 1° lower.</p>
<p><strong>Conditions</strong> are your own rules. On the <strong>Relays</strong> page, press <strong>Cond</strong> in a timer and choose, for example, temperature “is less than” 18. The heater then runs only when the timer is active and it is cold. You can add up to 10 rules to a timer, and all must be true.</p>
</div>

<div class="card help-card">
<h2>More senses to choose from</h2>
<p>I2C parts use the same four wires as above. SPI parts use pin 12 (clock), pin 11 (to the sensor), pin 13 (from the sensor) and one extra CS wire each.</p>
<div style="overflow-x:auto"><table>
<tbody><tr><th>Board or sensor</th><th>What it does</th><th>Connection</th></tr>
<tr><td>MCP3</td><td>16 ON/OFF contacts, such as doors and level switches</td><td>I2C</td></tr>
<tr><td>BME280</td><td>Temperature, humidity, air pressure</td><td>I2C</td></tr>
<tr><td>BH1750</td><td>Brightness, for lights at dusk</td><td>I2C</td></tr>
<tr><td>ADS1115</td><td>4 voltage inputs per board, 12 in total</td><td>I2C</td></tr>
<tr><td>MAX31865 + PT100 (3-wire)</td><td>Precise temperature</td><td>SPI, CS pin 10</td></tr>
<tr><td>MCP3008</td><td>8 voltage inputs</td><td>SPI, CS pin 21</td></tr>
</tbody></table></div>
<p>Voltage inputs must stay between 0 and 3.3 V. Pin 21 is meant for the LilyGO without touchscreen.</p>
</div>

<div class="card help-card">
<h2>All pinouts</h2>
<p><strong>LilyGO side pins</strong>, listed in order along each side. Always compare with the printing on your board.</p>
<div style="overflow-x:auto"><table>
<tbody><tr><th>No.</th><th>Side P2</th><th>Used for</th><th>Side P1</th><th>Used for</th></tr>
<tr><td>1</td><td>3V</td><td>Power for helpers</td><td>GND</td><td>Ground</td></tr>
<tr><td>2</td><td>1</td><td>I2C data (SDA)</td><td>GND</td><td>Ground</td></tr>
<tr><td>3</td><td>2</td><td>I2C clock (SCL)</td><td>43</td><td>Free (serial TX)</td></tr>
<tr><td>4</td><td>3</td><td>Free, special at start-up</td><td>44</td><td>Free (serial RX)</td></tr>
<tr><td>5</td><td>10</td><td>MAX31865 CS</td><td>18</td><td>Free</td></tr>
<tr><td>6</td><td>11</td><td>SPI to sensor</td><td>17</td><td>Free</td></tr>
<tr><td>7</td><td>12</td><td>SPI clock</td><td>21</td><td>MCP3008 CS</td></tr>
<tr><td>8</td><td>13</td><td>SPI from sensor</td><td>16</td><td>Free</td></tr>
<tr><td>9</td><td>NC</td><td>Not connected</td><td>NC</td><td>Not connected</td></tr>
<tr><td>10</td><td>NC</td><td>Not connected</td><td>GND</td><td>Ground</td></tr>
<tr><td>11</td><td>GND</td><td>Ground</td><td>GND</td><td>Ground</td></tr>
<tr><td>12</td><td>5V</td><td>USB power</td><td>3V</td><td>Power for helpers</td></tr>
</tbody></table></div>
<p><strong>On the LilyGO itself:</strong> pin 0 is the BOOT button, pin 14 the second button and pin 15 powers the screen. You do not wire these.</p>
<p><strong>MCP boards</strong> (pins printed along the board edges):</p>
<div style="overflow-x:auto"><table>
<tbody><tr><th>MCP pins</th><th>MCP1 (0x20)</th><th>MCP2 (0x21)</th><th>MCP3 (0x22)</th></tr>
<tr><td>A0 to A7</td><td>Buttons 1–8</td><td>Relays 1–8</td><td>Sensors 1–8</td></tr>
<tr><td>B0 to B7</td><td>Buttons 9–16</td><td>Relays 9–16</td><td>Sensors 9–16</td></tr>
<tr><td>VCC, GND</td><td colspan="3">LilyGO 3V and GND</td></tr>
<tr><td>SDA, SCL</td><td colspan="3">LilyGO pin 1 and pin 2</td></tr>
</tbody></table></div>
<p><strong>SPI boards</strong> (names can differ a little between makers):</p>
<div style="overflow-x:auto"><table>
<tbody><tr><th>LilyGO</th><th>MAX31865</th><th>MCP3008</th></tr>
<tr><td>3V</td><td>VIN</td><td>VDD and VREF</td></tr>
<tr><td>GND</td><td>GND</td><td>AGND and DGND</td></tr>
<tr><td>12</td><td>CLK</td><td>CLK</td></tr>
<tr><td>11</td><td>SDI</td><td>DIN</td></tr>
<tr><td>13</td><td>SDO</td><td>DOUT</td></tr>
<tr><td>10</td><td>CS</td><td>—</td></tr>
<tr><td>21</td><td>—</td><td>CS</td></tr>
</tbody></table></div>
<p><strong>Inputs on the sensor boards:</strong> ADS1115 pins A0 to A3 appear as “Sensor I2C 21” to “32” across three boards. MCP3008 pins CH0 to CH7 appear as “Sensor SPI 2” to “9”. The PT100 is “Sensor SPI 1”. BH1750, BME280 and the clock use only VCC, GND, SDA and SCL.</p>
</div>

<div class="card help-card">
<h2>Power: enough for everyone</h2>
<p>A good 5 V USB supply powers the LilyGO. Its <strong>3V pin</strong> then shares a little of that power with the helpers. Treat it as <strong>100 mA at most</strong>. That is fine for the MCP boards and a few small sensors, but not for relay boards, motors or lamps.</p>
<p>Give a relay board its own supply, with the voltage printed on it. Add up what all SSR inputs need when they are ON together, and keep each MCP below 125 mA in total. Join the GND of a separate supply to the LilyGO GND, unless the board’s instructions say its inputs are fully isolated.</p>
</div>

<div class="card help-card">
<h2>Good to know</h2>
<p>Keep the I2C wires short and away from mains cables. Without the clock module or internet, set the time again after a power cut. The two dots at the top right show WiFi (left) and time (right), and green is good. Holding the BOOT button for 5 seconds resets to factory settings and erases your settings.</p>
<p style="margin-top:24px">⚡ <strong>Warning:</strong> mains electricity is dangerous and can kill. Always ask a qualified electrician to connect anything that uses it, and put everything in a closed box.</p>
</div>
</div>

<div id="pg-about" style="display: none;">
<div class="card help-card">
<h2>About your switchboard</h2>
<p style="font-size:16px">A small board, a little colour screen, and a lot of possibilities.</p>
<p>This switchboard began as a timer and grew into a helper that can <strong>keep time, sense and decide</strong>. It can light a room, water a plant, run a model railway or keep a corner warm, and you set it all up in your web browser.</p>
<p><strong>What makes it special</strong></p>
<ul>
<li>Up to 16 relays, each with 8 timers.</li>
<li>Push buttons for when you want to decide by hand.</li>
<li>Sensors and conditions, so it reacts to the world around it.</li>
<li>Duration and pulsing, for gentle regulation and extra safety.</li>
<li>Its own web pages, with no cloud account needed.</li>
</ul>
<p><em>It is made to be explored. Try an idea, watch what happens, and make it better.</em></p>

<h2 style="margin-top:22px">Who made it</h2>
<p>By <strong>Lisa Price</strong>, building on the 16-channel timer by <strong>Raff Alds</strong>.</p>
<p>This is free software under the <strong>GPLv3</strong> licence: you may use, study, change and share it. If you pass it on, pass on the same freedoms and the source code too.</p>

<h2 style="margin-top:22px">Support this project</h2>
<p>You can download the code from Github: https://github.com/Tinkermaid/Timer-Relay-16-Channel</p>
<p>This program is large, nearly 10.000 Lines of code. Despite AI it was still weeks of work. If you like my Universal switch board or use it, a small donation would be very much appreciated.</p>
<p>Please donate via Paypal to:</p>
<p style="font-size:18px"><a href="https://www.paypal.com/donate/?business=Lisas4%40hotmail.com" target="_blank" rel="noopener">Lisas4@hotmail.com</a></p>
<p>If you want to write me, you can send E-mail to :</p>
<p><a href="mailto:LisaLP@gmx.net">LisaLP[at]gmx[dot]net</a><!--</p-->

</p><p style="font-size:12px;color:#90A4AE">It comes without any warranty. Mains wiring belongs in the hands of a qualified electrician.</p>
</div>
</div>

</div>
</div>

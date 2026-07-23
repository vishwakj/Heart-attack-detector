# ❤️ IoT-Based Heart Attack Detector

An IoT-enabled real-time heart monitoring system designed to track vital health parameters and provide emergency alerts during critical situations.

The system uses an **ESP32 microcontroller**, **MAX30102 biomedical sensor**, **GPS module**, and **Firebase cloud platform** to monitor heart rate and SpO₂ levels continuously. The collected health data is displayed locally and transmitted to the cloud for remote monitoring.

---

# 🚀 Features

- ❤️ Real-time Heart Rate Monitoring
- 🩸 Blood Oxygen (SpO₂) Level Monitoring
- 📡 Wireless Communication using ESP32 Wi-Fi
- ☁️ Firebase Real-Time Database Integration
- 📱 Remote Health Data Monitoring
- 🚨 Emergency Alert using Panic Button
- 📍 GPS-Based Location Tracking
- 📊 Live Health Parameter Updates

---

# 🏗️ System Architecture

```
MAX30102 Sensor
        |
        |
        ↓
ESP32 Microcontroller
        |
  -----------------
  |               |
 LCD Display   Firebase Cloud
                  |
                  |
          Remote Monitoring
                  |
                  |
          Emergency Response
```

---

# 🛠️ Hardware Components

| Component           | Description |
|---------------------|-------------|
| ESP32               | Main IoT controller with Wi-Fi connectivity |
| MAX30102            | Heart rate and SpO₂ monitoring sensor |
| GPS Module          | Real-time location tracking |
| LCD Display         | Displays health parameters |
| Panic Button        | Manual emergency activation |
| Power Supply        | Portable device operation |

---

# 💻 Software & Technologies

- Arduino IDE
- Embedded C/C++
- ESP32 Programming
- Firebase Realtime Database
- IoT Communication
- Cloud Data Monitoring

---

# ⚙️ Working Principle

1. The MAX30102 sensor continuously collects heart rate and SpO₂ readings.
2. ESP32 processes the sensor data.
3. Health information is displayed on the LCD screen.
4. Data is uploaded to Firebase through Wi-Fi.
5. If abnormal conditions are detected:
   - Emergency mode is activated.
   - GPS location is captured.
   - Alert information can be accessed remotely.

---

# 📂 Project Structure

#Architecture
<img width="1070" height="568" alt="image" src="https://github.com/user-attachments/assets/3db774e8-2226-43d3-9d9d-8d28ca5d8ba5" />
<img width="610" height="610" alt="image" src="https://github.com/user-attachments/assets/eef85b06-8c1d-493c-b145-ebf1a00b12b9" />

#Methodology
<img width="1134" height="1119" alt="image" src="https://github.com/user-attachments/assets/2a2bd8c1-d42c-45a3-b86e-1113b66d5778" />


---

# 📸 Project Demonstration
#Model Representatio
<img width="1606" height="750" alt="image" src="https://github.com/user-attachments/assets/316e89e8-fe5c-402b-aedf-06217c551818" />

#Alert Notification with Location
<img width="461" height="649" alt="image" src="https://github.com/user-attachments/assets/cc37958a-cddd-4cc3-8d10-6c8be481e877" />

<img width="467" height="648" alt="image" src="https://github.com/user-attachments/assets/1f335603-7330-401e-9d7d-f9236bbac0b6" />


---

# 🎯 Applications

- Remote patient monitoring
- Elderly healthcare assistance
- Home-based health tracking
- Emergency healthcare systems
- Smart IoT healthcare solutions

---

# 🔮 Future Enhancements

- AI-based heart disease risk prediction
- Mobile application integration
- Automatic SMS and calling alerts
- Machine learning-based health analysis
- Integration with hospital monitoring systems

---

# 📄 Research Publication

This project concept was explored as part of academic research and documentation.

*Title* : Heart Attack Detection by Heart Rate Monitoring  
*Publication* :Journal of Electronics and Information Technology(1009-5896)
*Year* : Volume 25 Issue 12 2025

#Published journal pager
[25-Dec-2025 (1).pdf](https://github.com/user-attachments/files/30318785/25-Dec-2025.1.pdf)
#acceptance Letter
[1120_Acceptance Letter JEIT.pdf](https://github.com/user-attachments/files/30318811/1120_Acceptance.Letter.JEIT.pdf)

---

# 🏆 Certifications
[27-JEIT-1120.pdf](https://github.com/user-attachments/files/30318801/27-JEIT-1120.pdf)

---

# 🤝 Support

If you find this project useful or have suggestions for improvements, feel free to:

- ⭐ Star this repository
- 🐛 Report issues
- 💡 Suggest new features
- 🤝 Contribute to improvements

For queries and collaboration:

📧 Email: vishwaradhyya@gmail.com

---

# 👨‍💻 Author

1.Vishwaradhyya K J

2.Keerthana S

3.C M Nelovna

4.Munikrishna G M

Computer Science Engineering (Data Science)

*Guide* : Dr. Chandrappa (Associate Professor -CSE(DS) NCET)

GitHub:  
https://github.com/vishwakj

LinkidIn:
www.linkedin.com/in/vishwaaradhyyakj

---

## ⚠️ Disclaimer

This project is developed for educational and research purposes only.

It is not intended to replace professional medical devices or medical diagnosis.

def get_recommendations(data):
    recs = []
    status = data.get("status", "GOOD")
    pm25 = float(data.get("pm25_ugm3", 0.0))
    mq135 = int(data.get("mq135_adc", 0))
    co = int(data.get("co_adc", 0))

    if status == "HAZARDOUS":
        recs.append("Evacuate non-essential personnel and enable maximum filtration.")
    elif status == "POOR":
        recs.append("Keep exhaust/purifier running and wear N95/FFP2 masks.")
    elif status == "MODERATE":
        recs.append("Increase cross-ventilation and monitor trend.")

    if pm25 >= 75.0:
        recs.append(f"High PM2.5 ({pm25} ug/m3)")
    if mq135 >= 2400:
        recs.append(f"Elevated VOC/air-quality ADC ({mq135})")
    if co >= 2200:
        recs.append(f"Elevated CO ADC ({co})")
    return recs

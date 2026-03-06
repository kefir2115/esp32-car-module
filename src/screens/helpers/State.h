class State {
public:
	static State &getState();

	float getLoad() const;
	float getFuel() const;
	long getEpoch() const;
	int getDeg() const;
	int getCarDeg() const;
	int getSpeed() const;
	int getRpm() const;
	bool getBluetooth() const;

	void setLoad(float v);
	void setFuel(float v);
	void setEpoch(long v);
	void setDeg(int v);
	void setCarDeg(int v);
	void setSpeed(int v);
	void setRpm(int v);
	void setBluetooth(bool v);
};
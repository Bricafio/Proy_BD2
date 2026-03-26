from fastapi import FastAPI
from API.controller.query_controller import router

app = FastAPI(title="DBMS API", version="1.0.0")

app.include_router(router)

@app.get("/")
def healthcheck() -> dict[str, str]:
	return {"status": "ok"}

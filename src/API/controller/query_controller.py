from fastapi import APIRouter

router = APIRouter()

@router.get("/hola")
def hola_mundo() -> dict[str, str]:
	return {"message": "Hola mundo"}

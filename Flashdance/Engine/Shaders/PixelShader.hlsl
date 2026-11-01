




float4 main(float4 input : SV_POSITION) : SV_TARGET
{
	return float4(input.x / 1920, input.y / 1080, 0.0f,1.0f);
}
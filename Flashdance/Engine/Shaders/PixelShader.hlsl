

struct PS_INPUT
{
	float4 pos : SV_Position; //For Rasterizer
	float3 worldPos : WORLDPOS; //For Math use
};



float4 main(PS_INPUT input) : SV_Target
{
	float4 a = float4(1.0f, 1.0f, 1.0f, 1.0f);
	float4 b = float4(0.0f, 0.0f, 0.0f, 0.0f);
	
	
	//I dont understand how, but it works
	float tileSize = 0.3f;
	float2 uv = input.worldPos.xz;
	float2 cell = floor(uv * tileSize) * 0.5f;
	float mask = frac(cell.x + cell.y) * 2;
	
	return lerp(a, b, mask);
	
}
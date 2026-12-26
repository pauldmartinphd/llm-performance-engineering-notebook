# Direct Maya model-discovery responses

User-supplied responses, November 12, 2026, 21:25:03 (export timestamp; timezone unspecified). JSON is reformatted; shell prompts and surrounding transcript are omitted. These are metadata responses, not inference tests.

## Service on port 8081

```json
{
  "object": "list",
  "data": [
    {
      "id": "deepseek-v4.1-flash",
      "object": "model",
      "status": {
        "value": "loaded"
      },
      "meta": {
        "n_ctx": 1048576
      },
      "context_length": 1048576,
      "architecture": {
        "input_modalities": [
          "text",
          "image"
        ],
        "output_modalities": [
          "text"
        ]
      }
    }
  ]
}
```

## Service on port 8082

```json
{
  "object": "list",
  "data": [
    {
      "id": "glm-5.3-flash",
      "object": "model",
      "status": {
        "value": "loaded"
      },
      "meta": {
        "n_ctx": 1048576
      },
      "context_length": 1048576,
      "architecture": {
        "input_modalities": [
          "text",
          "image",
          "video"
        ],
        "output_modalities": [
          "text"
        ]
      }
    }
  ]
}
```

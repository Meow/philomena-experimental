defmodule PhilomenaMedia.Analyzers.Result do
  @moduledoc """
  The analysis result.

  - `:animated?` - whether the media file is animated
  - `:dimensions` - the maximum dimensions of the media file, as `{width, height}`
  - `:duration` - the maximum duration of the media file, or 0 if not applicable
  - `:extension` - the file extension the media file should take, based on its contents
  - `:mime_type` - the MIME type the media file should take, based on its contents
  - `:video_format` - the codec used for visual content in the media fil, or nil
  - `:audio_format` - the codec used for auditory content in the media fil, or nil
  - `:subtitle_format` - the codec used for textual content in the media file, or nil

    The presence of this value indicates the file has at least one subtitle track and
    that they are all the same type. Currently this can only be nil or `"webvtt"`
    (for WebM).

  ## Example

      %Result{
        animated?: false,
        dimensions: {800, 600},
        duration: 0.0,
        extension: "png",
        mime_type: "image/png",
        video_format: "png",
        audio_format: nil,
        subtitle_format: nil,
      }

  """

  @type t :: %__MODULE__{
          animated?: boolean(),
          dimensions: {integer(), integer()},
          duration: float(),
          extension: String.t(),
          mime_type: String.t(),
          video_format: String.t() | nil,
          audio_format: String.t() | nil,
          subtitle_format: String.t() | nil
        }

  @enforce_keys [
    :animated?,
    :dimensions,
    :duration,
    :extension,
    :mime_type,
    :video_format,
    :audio_format,
    :subtitle_format
  ]

  defstruct animated?: false,
            dimensions: {0, 0},
            duration: 0.0,
            extension: "",
            mime_type: "application/octet-stream",
            video_format: nil,
            audio_format: nil,
            subtitle_format: nil
end


# Youtube Educational Filter - AI Chrome Extension

## Video Demo: 
    https://www.youtube.com/watch?v=_YuZBRQRBX8

## Description: 
    YouTube has a ton of educational content, but users often get distracted by all the other videos on their page. 
    This extension solves that problem by hiding all those videos using AI.
    
    The classifier model is trained using a dataset of YouTube titles and is deployed fully in the browser using 
    TensorFlow.js. The extension runs on the YouTube homepage. Titles that are predicted non-productive are hidden from view.
    The model uses natural language processing to understand the semantics of each title. The model is deployed client side in the 
    browser itself with the help of Tensorflow.js.

    The title is passed to the machine learning classification model and the model returns a score in the range of 0 to 1 that 
    determines if the video is educational or not. Using this output, the extension manipulates the DOM thus removing or hiding 
    the video from the home page.


## Tech Stack

**Frontend:** Javascript, Chrome Extension APIs, Tensorflow.js

**Machine Learning:** Python, Tensorflow, pandas, NumPy

**Model Deployment:** Tensorflow.js 






## Appendix

#### content.js - Contains Core Logic of the Extension
    Content.js is the most important part of the chrome extension. It loads the tokenizer vocabulary (word_index.json) 
    used to convert words into numerical input for the model. Then it also loads the TensorFlow.js machine learning model into 
    the browser.This model predicts whether a video title is educational or not. Then the preprocessor function
    converts a video title into a tensor. Unknown words are mapped to the OOV (Out-of-Vocabulary) token. The filter 
    videos function selects all video titles on the YouTube homepage. Uses the model to classify each title and hides 
    non-educational videos by setting style;display = 'none'. YouTube dynamically loads videos as you scroll. So the 
    MutationObserver listens for changes in the DOM and runs filterVideos() when new videos are added.

#### manifest.json 
    This has the overall details about the extension, like the permisons, the content-scripts, web accessible resources 
    and the version details about the extension. This file is necessary for a chrome extension as it is used by chrome 
    to access the extension details.

#### word_index.json 
    The trained neural network model accepts numerical sequences as input. But YouTube titles are text, which must be 
    transformed the same way as during training to a numerical sequence. It contains the vocabulary index generated during 
    the training phase of the model and is used during inference to convert input text (YouTube video titles) into sequences of 
    integers that the model can understand.

#### chrome_ext.ipynb

    The file `chrome_ext.ipynb` is a Colab Notebook that contains the entire machine learning pipeline used to train the model 
    for this Chrome extension. This model is responsible for classifying whether a YouTube video title is productive
    (educational/informative) or non-productive(entertainment or distracting), which the extension then uses to filter 
    videos on YouTube.

#### tf.es2017.js
    The file tf.es2017.js is the TensorFlow.js runtime included locally in this project to enable deep 
    learning model inference directly in the browser. This JavaScript file provides the environment needed to 
    run the exported neural network model (model.json) inside the content.js script of the Chrome extension. 
    This file is critical for the client-side machine learning inference in your Chrome extension.

---

###  Overview of Colab Notebook

This notebook performs the following tasks:

1. **Data Loading**  
   Loads a labeled CSV dataset of YouTube video titles and their corresponding binary labels (`0 = non-productive`, `1 = productive`).

2. **Preprocessing**  
   - Tokenizes video titles into sequences of integers.
   - Pads/truncates sequences to a uniform length.
   - Builds a `word_index` dictionary for future use in inference.

3. **Model Building**  
   Constructs a simple yet effective **text classification model** using TensorFlow/Keras with layers like:
   - `Embedding`
   - `GlobalAveragePooling1D`
   - `Dense` (hidden and output layers)

4. **Training**  
   Trains the model using the preprocessed data, tracking accuracy and loss over time.

5. **Evaluation**  
   Evaluates model performance on a test/validation split.

6. **Exporting Artifacts**  
   - Saves the model in `model.json` and weights in TensorFlow.js format.
   - Saves the `word_index.json` file required by `content.js`.

---

### 📁 Files Generated

The notebook produces several important artifacts used by the Chrome extension:

| File                | Description                                                     |
|---------------------|-----------------------------------------------------------------|
| `model.json`        | The trained model architecture and weights (TensorFlow.js)      |
| `word_index.json`   | Vocabulary mapping for converting text to sequences             |
| `chrome_ext.ipynb`  | The training pipeline code in Colab format                    |
| `training_data.csv` | Input dataset of YouTube titles and binary labels               |

---
## Acknowledgements

 - Big Thank You to the CS50x team - David J Malan and everyone else for the support throughout the course


## Authors

- [Jivitesh M S](https://github.com/jiviteshms)


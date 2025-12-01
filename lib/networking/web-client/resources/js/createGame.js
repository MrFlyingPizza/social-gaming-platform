/**
 * createGame.js
 * Handles game creation functionality
 */

import { CSS_CLASSES, MESSAGES, FILE, TIMING, PROTOCOL, CLOSE_CODE } from './constants.js';
import { setStatus, clearStatus, toggleDisplay, transitionToActiveConnection, handleWebSocketClose } from './utils.js';

/**
 * Initializes create game functionality
 * @param {Object} elements - DOM elements
 * @param {Object} state - Application state
 * @param {Function} resetCallback - Callback to reset state
 */
export function initCreateGame(elements, state, resetCallback) {
    const {
        gameFileInput,
        createGameBtn,
        createGameStatus,
        fileInfo,
        createGamePanel,
        joinGamePanel,
        connectionControls,
        messagesContainer,
        messageInput
    } = elements;

    // File input change handler
    gameFileInput.addEventListener('change', (event) => {
        const file = event.target.files[0];

        if (file) {
            // Validate file extension
            if (!file.name.endsWith(FILE.EXTENSION)) {
                setStatus(createGameStatus, MESSAGES.SELECT_GAME_FILE, CSS_CLASSES.ERROR);
                createGameBtn.disabled = true;
                toggleDisplay(fileInfo, false);
                state.selectedGameFile = null;
                return;
            }

            // Store the file
            state.selectedGameFile = file;

            // Display file info
            fileInfo.innerHTML = `
                <strong>Selected:</strong> ${file.name}<br>
                <strong>Size:</strong> ${(file.size / FILE.SIZE_UNIT).toFixed(2)} KB
            `;
            toggleDisplay(fileInfo, true);

            // Enable create button
            createGameBtn.disabled = false;
            clearStatus(createGameStatus);
        } else {
            state.selectedGameFile = null;
            createGameBtn.disabled = true;
            toggleDisplay(fileInfo, false);
        }
    });

    // Create Game button handler
    createGameBtn.addEventListener('click', async () => {
        if (!state.selectedGameFile) {
            setStatus(createGameStatus, MESSAGES.SELECT_FILE_FIRST, CSS_CLASSES.ERROR);
            return;
        }

        setStatus(createGameStatus, MESSAGES.CONNECTING);

        // Set create connection state
        state.isCreateConnection = true;

        try {
            // Create WebSocket connection
            state.ws = new WebSocket(state.wsUrl);

            // Connection opened successfully
            state.ws.onopen = async (event) => {
                console.log('WebSocket connection established for game creation');
                setStatus(createGameStatus, MESSAGES.UPLOADING_FILE);

                try {
                    // First, send the CREATE command as text
                    state.ws.send(PROTOCOL.CREATE_COMMAND);
                    console.log('Sent CREATE command');

                    // Wait a bit to ensure command is processed
                    await new Promise(resolve => setTimeout(resolve, TIMING.CREATE_DELAY_MS));

                    // Read file as binary data
                    const arrayBuffer = await state.selectedGameFile.arrayBuffer();

                    // Send the binary file data
                    state.ws.send(arrayBuffer);
                    console.log(`Sent game file: ${state.selectedGameFile.name} (${arrayBuffer.byteLength} bytes)`);

                } catch (error) {
                    console.error('Error uploading file:', error);
                    setStatus(createGameStatus, MESSAGES.UPLOAD_FAILED, CSS_CLASSES.ERROR);
                }
            };

            // Connection failed
            state.ws.onerror = (error) => {
                console.error('WebSocket error:', error);
                setStatus(createGameStatus, MESSAGES.CONNECTION_FAILED, CSS_CLASSES.ERROR);
                state.isCreateConnection = false;
            };

            // Connection closed
            state.ws.onclose = (event) => {
                handleWebSocketClose(event, () => {
                    resetCallback();
                    state.ws = null;
                });
                state.isCreateConnection = false;
            };

            // Handle server responses
            state.ws.onmessage = (event) => {
                console.log('Server response:', event.data);

                if (state.isCreateConnection) {
                    // Expecting CREATE response
                    if (event.data === PROTOCOL.CREATE_COMMAND) {
                        console.log('Received expected CREATE response');
                        setStatus(createGameStatus, MESSAGES.GAME_CREATED, CSS_CLASSES.SUCCESS);

                        // Transition to active connection UI
                        transitionToActiveConnection(
                            { createGamePanel, joinGamePanel, connectionControls, messagesContainer, messageInput },
                            MESSAGES.GAME_CREATED,
                            state.ws,
                            (event) => handleWebSocketClose(event, () => {
                                resetCallback();
                                state.ws = null;
                            })
                        );

                        // No longer a create connection
                        state.isCreateConnection = false;
                    } else {
                        // Unexpected message - close connection
                        console.error('Unexpected server message:', event.data);
                        state.ws.close(CLOSE_CODE.NORMAL, MESSAGES.UNEXPECTED_MESSAGE);
                    }
                } else {
                    // Regular echo message after creating
                    const { displayMessage } = await import('./utils.js');
                    displayMessage(messagesContainer, event.data);
                }
            };

        } catch (error) {
            console.error('Error creating WebSocket:', error);
            setStatus(createGameStatus, MESSAGES.CONNECTION_FAILED, CSS_CLASSES.ERROR);
            state.isCreateConnection = false;
        }
    });
}
